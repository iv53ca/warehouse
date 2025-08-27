/* @file main.cpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief main function
 * @version 0.1
 * @date 04-11-2022
 *
 * @copyright Copyright (c) 2022 Luftera
 * @todo this is a mess[04-11-2022]
 */

//WAREHOUSE_1 !!!

//have no idea why that was added =/
#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <iostream>
#include <iomanip>
#include "PcapReader.hpp"
#include "OdometrReader.hpp"
#include "PacketProcessor.hpp"
#include "cloudCoordinateOperations.h"
#include <fstream>
#include <ctime>
#include <vector>
#include <filesystem>
#include "fullConf.hpp"

//std::ofstream logFile("log.txt");
//struct LogRedirect {
//    LogRedirect() {
//        std::cout.rdbuf(logFile.rdbuf());
//        std::cerr.rdbuf(logFile.rdbuf());
//    }
//} logRedirect;

#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <limits>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>=
#include <utility>


struct Zone {                                // осевой вырез (min / max)
    double x_min{}, x_max{};
    double y_min{}, y_max{};
    double z_min{}, z_max{};
    bool   complete = false;
};

static void dump_grid(const std::vector<double>& g,
                      const Zone& z,
                      double step,
                      int nx, int ny,
                      const std::string& folder,
                      int i, int j)
{
    std::ofstream fout(folder + "/axes_"
                       + std::to_string(i) + "_"
                       + std::to_string(j) + ".txt");

    // Выводим с достаточной точностью
    fout << std::fixed << std::setprecision(6);

    for (int iy = 0; iy <= ny; ++iy) {
        for (int ix = 0; ix <= nx; ++ix) {
            double x = z.x_min + ix * step;
            double y = z.y_min + iy * step;
            double zval = g[iy*(nx+1)+ix];
            // Пропускаем невычисленные значения, чтобы не мешать CloudCompare
            if (std::isfinite(zval))
                fout << x << ' ' << y << ' ' << zval << '\n';
        }
    }
}

/* ── утилита для коротких логов ──────────────────────────────────────────── */
auto now_str = [] {                     // HH:MM:SS локальное время
    auto  t  = std::chrono::system_clock::to_time_t(
            std::chrono::system_clock::now());
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buf[9];  std::strftime(buf, sizeof(buf), "%H:%M:%S", &tm);
    return std::string(buf);
};
#define LOG(msg) (std::cout << '[' << now_str() << "] " << msg << '\n')

/* ── константы, типы ─────────────────────────────────────────────────────── */
constexpr double DENSITY_SOUTH = 2.76;
constexpr double DENSITY_NORTH = 2.82;

using Vec3   = std::array<double, 3>;        // X Y Z
using Vec4   = std::array<double, 4>;        // X Y Z Rf
using Result = std::pair<std::vector<Vec3>, std::vector<Vec3>>;

/* ═════════════════════════════════ геометрия ══════════════════════════════ */
// stage — имя папки-этапа, например "raw", "raw_surface", "filling", "interpolation" и т.д.
void merge_zone_blocks(const std::string& stage) {
    namespace fs = std::filesystem;
    // Создаём директорию для итогов
    fs::path global_dir = fs::path(stage) / "global";
    fs::create_directories(global_dir);

    for (const std::string zone : {"south", "north"}) {
        fs::path zone_dir = fs::path(stage) / zone;
        fs::path out_path = global_dir / (zone + ".txt");

        std::ofstream out(out_path, std::ios::trunc);
        if (!out) {
            std::cerr << "Не удалось открыть для записи " << out_path << "\n";
            continue;
        }

        // Собираем все .txt-файлы в этой зоне
        std::vector<fs::path> block_files;
        if (fs::exists(zone_dir)) {
            for (auto& entry : fs::directory_iterator(zone_dir)) {
                if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                    block_files.push_back(entry.path());
                }
            }
        }

        // Сортируем по имени, чтобы был порядок axes_0_0, axes_0_1, …
        std::sort(block_files.begin(), block_files.end());

        // Конкатенируем
        for (auto& file : block_files) {
            std::ifstream in(file);
            if (!in) {
                std::cerr << "  Не удалось открыть " << file << "\n";
                continue;
            }
            out << in.rdbuf();
        }
        std::cout << "Creation " << out_path << "\n";
    }
}

/* -------- объём между «базой» и «крышкой» на регулярной XY-сетке --------- */
double compute_volume_grid(const std::vector<Vec3>& zone_pts,
                           const std::vector<Vec3>& surf_pts,
                           const Zone& z,
                           double step = 0.1,
                           const std::string& zone_name = "global_wrong",
                           int idx_i = 0,
                           int idx_j = 0)
{
    {
        using namespace std::filesystem;
        create_directories("raw/south");
        create_directories("raw/north");
        create_directories("raw_surface/south");
        create_directories("raw_surface/north");
        create_directories("medium/south");
        create_directories("medium/north");
        create_directories("filling/south");
        create_directories("filling/north");
        create_directories("interpolation/south");
        create_directories("interpolation/north");
    }

    const int nx = static_cast<int>(std::floor((z.x_max - z.x_min) / step)) + 1;
    const int ny = static_cast<int>(std::floor((z.y_max - z.y_min) / step)) + 1;
    const size_t NN = static_cast<size_t>(nx + 1) * (ny + 1);

    {
        std::ofstream grid_axes_out(
                "axes_grid/" + zone_name + "/axes_" +
                std::to_string(idx_i) + "_" +
                std::to_string(idx_j) + ".txt");
        for (int iy = 0; iy <= ny; ++iy) {
            for (int ix = 0; ix <= nx; ++ix) {
                double x = z.x_min + ix * step;
                double y = z.y_min + iy * step;
                grid_axes_out << x << ' ' << y << '\n';
            }
        }
    }

    std::vector<double> base(NN, std::numeric_limits<double>::quiet_NaN());
    std::vector<int>    base_cnt(NN, 0);
    std::vector<double> top (NN, -std::numeric_limits<double>::infinity());

    auto nidx = [nx](int ix, int iy){ return static_cast<size_t>(iy)*(nx+1)+ix; };
    // 1) дамп “до” (raw_before_interpolation)
    { // raw: точки зоны
        std::ofstream fout("raw/" + zone_name +
                           "/axes_" + std::to_string(idx_i) + "_" +
                           std::to_string(idx_j) + ".txt");
        for (auto &p : zone_pts)
            if (p[0]>=z.x_min && p[0]<=z.x_max &&
                p[1]>=z.y_min && p[1]<=z.y_max)
                fout << p[0] << ' ' << p[1] << ' ' << p[2] << '\n';
    }
    /* базовая поверхность = среднее Z поверхности в узле */
    for (const auto& p : surf_pts) {
        if (p[0] < z.x_min || p[0] > z.x_max ||
            p[1] < z.y_min || p[1] > z.y_max) continue;
        int ix = static_cast<int>(std::round((p[0] - z.x_min) / step));
        int iy = static_cast<int>(std::round((p[1] - z.y_min) / step));
        size_t k = nidx(ix, iy);
        if (std::isnan(base[k])) base[k] = 0.0;
        base[k] += p[2]; ++base_cnt[k];
    }
    for (size_t k = 0; k < NN; ++k) if (base_cnt[k]) base[k] /= base_cnt[k];

    {
        std::ofstream base_axes_out(
                "medium/" + zone_name + "/axes_" +
                std::to_string(idx_i) + "_" +
                std::to_string(idx_j) + ".txt");
        for (int iy = 0; iy <= ny; ++iy) {
            for (int ix = 0; ix <= nx; ++ix) {
                size_t k = nidx(ix,iy);
                double x = z.x_min + ix * step;
                double y = z.y_min + iy * step;
                base_axes_out << x << ' ' << y << ' ' << base[k] << '\n';
            }
        }
    }

    /* крышка = максимум Z точек зоны */
    for (const auto& p : zone_pts) {
        int ix = static_cast<int>(std::round((p[0] - z.x_min) / step));
        int iy = static_cast<int>(std::round((p[1] - z.y_min) / step));
        if (ix < 0 || ix > nx || iy < 0 || iy > ny) continue;
        top[nidx(ix, iy)] = std::max(top[nidx(ix, iy)], p[2]);
    }

    { // raw_surface: точки поверхности
        std::ofstream fout("raw_surface/" + zone_name +
                           "/axes_" + std::to_string(idx_i) + "_" +
                           std::to_string(idx_j) + ".txt");
        for (auto &p : surf_pts)
            if (p[0]>=z.x_min && p[0]<=z.x_max &&
                p[1]>=z.y_min && p[1]<=z.y_max)
                fout << p[0] << ' ' << p[1] << ' ' << p[2] << '\n';
    }

    auto fill_linear = [&](std::vector<double>& g) {
        // 1. Горизонтальная «вправо-влево»
        for (int iy = 0; iy <= ny; ++iy) {
            double last = std::numeric_limits<double>::quiet_NaN();
            // влево→вправо
            for (int ix = 0; ix <= nx; ++ix) {
                size_t k = nidx(ix, iy);
                if (std::isfinite(g[k])) last = g[k];
                else if (std::isfinite(last)) g[k] = last;
            }
            // вправо→влево
            last = std::numeric_limits<double>::quiet_NaN();
            for (int ix = nx; ix >= 0; --ix) {
                size_t k = nidx(ix, iy);
                if (std::isfinite(g[k])) last = g[k];
                else if (std::isfinite(last)) g[k] = last;
            }
        }
        // 2. Вертикальная «вниз-вверх»
        for (int ix = 0; ix <= nx; ++ix) {
            double last = std::numeric_limits<double>::quiet_NaN();
            // сверху→снизу
            for (int iy = 0; iy <= ny; ++iy) {
                size_t k = nidx(ix, iy);
                if (std::isfinite(g[k])) last = g[k];
                else if (std::isfinite(last)) g[k] = last;
            }
            // снизу→сверху
            last = std::numeric_limits<double>::quiet_NaN();
            for (int iy = ny; iy >= 0; --iy) {
                size_t k = nidx(ix, iy);
                if (std::isfinite(g[k])) last = g[k];
                else if (std::isfinite(last)) g[k] = last;
            }
        }
    };

// И выжимаете так:
    fill_linear(base);   // заполняем «нижнюю» сетку
    fill_linear(top );   // заполняем «верхнюю» сетку

    // 2) дамп “после заполнения дырок” (raw_after_filling)
    dump_grid(base, z, step, nx, ny, "filling/"       + zone_name, idx_i, idx_j);

    // 3) билинейка + дамп “после интерполяции” (raw_after_interpolation)
    const double cell_area = step*step;
    double V = 0;
    std::vector<double> dz_grid(nx*ny, 0.0);
    for (int iy = 0; iy < ny; ++iy) {
        for (int ix = 0; ix < nx; ++ix) {
            size_t k11=nidx(ix,iy), k12=nidx(ix+1,iy),
                    k21=nidx(ix,iy+1), k22=nidx(ix+1,iy+1);
            double sum_top = top[k11] + top[k12] + top[k21] + top[k22];
            double sum_base= base[k11]+ base[k12]+ base[k21]+ base[k22];
            double avg_top  = sum_top  * 0.25;
            double avg_base = sum_base * 0.25;
            double dz = std::max(0.0, avg_top - avg_base);
            dz_grid[iy*nx + ix] = dz;
            V += dz * cell_area;
        }
    }
    {
        std::ofstream fout("interpolation/" + zone_name +
                           "/axes_" + std::to_string(idx_i) + "_" +
                           std::to_string(idx_j) + ".txt");
        for (int iy = 0; iy < ny; ++iy) {
            for (int ix = 0; ix < nx; ++ix) {
                size_t k11=nidx(ix,iy), k12=nidx(ix+1,iy),
                        k21=nidx(ix,iy+1), k22=nidx(ix+1,iy+1);
                double x     = z.x_min + ix*step;
                double y     = z.y_min + iy*step;
                double z_val = (top[k11] + top[k12] + top[k21] + top[k22]) * 0.25;
                fout << x << ' ' << y << ' ' << z_val << '\n';
            }
        }
    }
    return V;
}

/* ═════════════════════ утилиты (простые) ══════════════════════════════════ */
void swap_xy(std::vector<Vec3>& v){ for(auto& p:v) std::swap(p[0],p[1]); }

/* печать предупреждения, если облако вылезает за пределы Zone */
bool check_bounds(const std::vector<Vec3>& pts,const Zone& z,const std::string& lbl){
    if(pts.empty()) return true;
    Vec3 lo=pts.front(), hi=pts.front();
    for(const auto& p:pts) for(int i=0;i<3;++i){
            lo[i]=std::min(lo[i],p[i]); hi[i]=std::max(hi[i],p[i]); }
    bool ok=(lo[0]>=z.x_min&&hi[0]<=z.x_max)&&
            (lo[1]>=z.y_min&&hi[1]<=z.y_max)&&
            (lo[2]>=z.z_min&&hi[2]<=z.z_max);
    if(!ok) std::cerr<<"⚠️  "<<lbl<<" out of bounds\n";
    return ok;
}

/* ═════════════════════ I/O helpers ════════════════════════════════════════ */
std::vector<Vec4> load_data(const std::string& f="FullWarehouse.txt"){
    std::ifstream in(f); if(!in) throw std::runtime_error("open "+f);
    std::vector<Vec4> v; Vec4 t;
    while(in>>t[0]>>t[1]>>t[2]>>t[3]) v.push_back(t);
    if(v.empty()) throw std::runtime_error(f+" empty");
    return v;
}

std::vector<Vec3> load_surface(const std::string& f){
    std::ifstream in(f); if(!in) throw std::runtime_error("open "+f);
    std::vector<Vec3> s; std::string line;
    while(std::getline(in,line)){
        if(line.empty()||line.rfind("//",0)==0||line[0]=='#') continue;
        std::istringstream ss(line); Vec3 p;
        if(ss>>p[0]>>p[1]>>p[2]) s.push_back(p);
    }
    if(s.empty()) throw std::runtime_error(f+" empty/format");
    return s;
}

std::vector<Zone> load_zones(const std::string& f="config.toml"){
    std::ifstream in(f); if(!in) throw std::runtime_error("config.toml missing");
    const std::regex rx(R"(cut_(x|y|z)\s*=\s*\[\s*([-\d.]+)\s*,\s*([-\d.]+)\s*\])");
    std::vector<Zone> z; Zone cur{};
    std::string line;
    while(std::getline(in,line)){
        if(line.rfind("[zone_", 0) == 0) { if(cur.complete) z.push_back(cur); cur = {}; continue; }
        std::smatch m; if(std::regex_search(line,m,rx)){
            double a=std::stod(m[2]), b=std::stod(m[3]);
            if(m[1]=="x"){cur.x_min=a;cur.x_max=b;}
            else if(m[1]=="y"){cur.y_min=a;cur.y_max=b;}
            else {cur.z_min=a;cur.z_max=b;cur.complete=true;}
        }
    }
    if(cur.complete) z.push_back(cur);
    if(z.size()<2) throw std::runtime_error("zones not found");
    return z;
}

/* split points into two vectors by zones from config ---------------------------------------- */
static inline bool inside(const Vec3& p,const Zone& z) noexcept{
    return p[0]>=z.x_min&&p[0]<=z.x_max &&
           p[1]>=z.y_min&&p[1]<=z.y_max &&
           p[2]>=z.z_min&&p[2]<=z.z_max;
}
Result split_by_zones(const std::vector<Vec4>& data,const std::string& cfg="config.toml"){
    const auto z=load_zones(cfg);
    std::vector<Vec3> a,b; a.reserve(data.size()); b.reserve(data.size());
    for(const auto& v:data){
        Vec3 p{v[0],v[1],v[2]};
        if(inside(p,z[0])) a.push_back(p); else if(inside(p,z[1])) b.push_back(p);
    }
    return {a,b};
}

/* ═════════════ расчёт по «крупным» ячейкам ════════════════════════════════ */
// ------------ SOUTH (zone-1) ----------------------------------------------
void south_cells(const std::vector<Vec3>& zone,
                 const std::vector<Vec3>& surf,
                 const Zone& z,
                 double vol_total,            // объём по сетке
                 std::ofstream& fout,
                 double density)
{
    const double DY1 = 5.6, DYmid = 6.0, DYlast = 5.6, DX = 8.75;

    /* формируем список «высот» строк вдоль X */
    std::vector<double> rows{DY1};
    for (double len = (z.x_max - z.x_min) - DY1 - DYlast;
         len > DYmid / 2; len -= DYmid) rows.push_back(DYmid);
    rows.push_back(DYlast);                           // 36 строк (17-52)

    struct Cell { int y, x; double v; };              // храним порядок вывода
    std::vector<Cell> cells;  cells.reserve(36 * 3);

    double sum_cell_vol = 0.0;
    double x0 = z.x_min;  int y_idx = 17;

    for (double dh : rows) {
        double y0 = z.y_min;
        const double step = 0.1;
        for (int col = 0; col < 3; ++col) {
            // вот подзона ячейки
            Zone sub{x0, x0 + dh,
                     y0, y0 + DX,
                     z.z_min, z.z_max,
                     true};

            // вычисляем объём и сразу дампим все сетки для этой подзоны
            double v = compute_volume_grid(zone, surf, sub,
                                           step,
                                           "south", y_idx, col+1);

            sum_cell_vol += v;
            cells.push_back({y_idx, col + 1, v});
            std::cout << "Cell Y=" << y_idx
                      << ", X="   << (col + 1)
                      << " : "    << v << " m³\n";
            y0 += DX;
        }
        x0 += dh; ++y_idx;
    }
    std::cout << "** south cells sum = " << sum_cell_vol
              << " m³  (diff " << vol_total - sum_cell_vol << " m³)\n";

    /* --- нормировка объёмов --- */
    double k = (sum_cell_vol > 0) ? vol_total / sum_cell_vol : 1.0;

    LOG("south k = " << k);        // ← добавь

    for (const auto& c : cells) {
        double v_adj = c.v * k;
        double mass  = v_adj * density;
        fout << "southwarehouse\t" << c.y << '\t' << c.x << '\t'
             << std::fixed << std::setprecision(2)
             << v_adj << '\t' << density << '\t' << mass << '\n';
    }
}

// ------------ NORTH (zone-2) ----------------------------------------------
void north_cells(const std::vector<Vec3>& zone,
                 const std::vector<Vec3>& surf,
                 const Zone& z,
                 double vol_total,            // объём по сетке
                 std::ofstream& fout,
                 double density)
{
    constexpr int N_ROWS = 116 - 77 + 1;
    const double DX = 8.75, DY = 6.0;

    struct Cell { int y, x; double v; };
    std::vector<Cell> cells;  cells.reserve(N_ROWS * 3);

    double sum_cell_vol = 0.0;
    double x0 = z.x_min;  int y_idx = 77;

    for (int row = 0; row < N_ROWS; ++row) {
        const double step = 0.1;  // разрешение мелкой сетки
        double dh = DY;          // каждая строка по X = 6.0 м
        double x1 = x0 + dh;
        double y0 = z.y_min;

        for (int col = 0; col < 3; ++col) {
            // строим подзону для текущей ячейки
            Zone sub{
                    x0,  x1,          // X-диапазон
                    y0,  y0 + DX,     // Y-диапазон
                    z.z_min, z.z_max, // Z-диапазон (тот же)
                    true
            };

            // считаем объём и дампим сетки для этой ячейки
            double v = compute_volume_grid(zone, surf, sub,
                                           step,
                                           "north", y_idx, 3 - col);

            sum_cell_vol += v;
            cells.push_back({y_idx, 3 - col, v});
            std::cout << "Cell Y=" << y_idx
                      << ", X="   << (3 - col)
                      << " : "    << v << " m³\n";

            y0 += DX;
        }
        x0 = x1;
        ++y_idx;
    }
    std::cout << "** north cells sum = " << sum_cell_vol
              << " m³  (diff " << vol_total - sum_cell_vol << " m³)\n";

    /* --- нормировка объёмов --- */
    double k = (sum_cell_vol > 0) ? vol_total / sum_cell_vol : 1.0;

    LOG("north k = " << k);        // ← добавь

    for (const auto& c : cells) {
        double v_adj = c.v * k;
        double mass  = v_adj * density;
        fout << "northwarehouse\t" << c.y << '\t' << c.x << '\t'
             << std::fixed << std::setprecision(2)
             << v_adj << '\t' << density << '\t' << mass << '\n';
    }
}

/* ═════════════════════════════ main ═══════════════════════════════════════ */
void calculate_volumes()
{
    try{
        LOG("loading data…");
        const auto raw    = load_data();
        auto [zone1,zone2]= split_by_zones(raw);

        auto south_surf = load_surface("south_base_surface_rotate.txt");
        auto north_surf = load_surface("north_base_surface_rotate.txt");

        const auto cfg = load_zones();
        check_bounds(zone1,cfg[0],"zone-1 points");
        check_bounds(zone2,cfg[1],"zone-2 points");

        LOG("computing volumes…");
        double V_s=compute_volume_grid(zone1,south_surf,cfg[0]);
        double V_n=compute_volume_grid(zone2,north_surf,cfg[1]);

        LOG("open forSQL.tmp");
        std::ofstream sql("forSQL.tmp");
        if(!sql) throw std::runtime_error("cannot create forSQL.tmp");
        sql<<std::fixed<<std::setprecision(2)
           <<"southwarehouse\t0\t0\t"<<V_s<<'\t'<<DENSITY_SOUTH<<'\t'<<V_s*DENSITY_SOUTH<<'\n'
           <<"northwarehouse\t0\t0\t"<<V_n<<'\t'<<DENSITY_NORTH<<'\t'<<V_n*DENSITY_NORTH<<'\n';

        LOG("writing south cells…"); south_cells(zone1,south_surf,cfg[0],V_s,sql,DENSITY_SOUTH);
        LOG("writing north cells…"); north_cells(zone2,north_surf,cfg[1],V_n,sql,DENSITY_NORTH);
        sql.close(); LOG("forSQL.tmp closed");

        LOG("rename forSQL.tmp → forSQL.txt");
        std::remove("forSQL.txt");
        if(std::rename("forSQL.tmp","forSQL.txt")!=0) std::perror("rename failed");

        std::cout<<"\nSummary:\n"
                 <<"South volume : "<<V_s<<" m³, mass "<<V_s*DENSITY_SOUTH<<" t\n"
                 <<"North volume : "<<V_n<<" m³, mass "<<V_n*DENSITY_NORTH<<" t\n";
    }
    catch(const std::exception& e){
        std::cerr<<"Error: "<<e.what()<<'\n';
    }
}

int main(int argc, char** argv)
{
//    std::ofstream logFile("log.txt"); // или использовать argv[4] при желании
//    if (!logFile.is_open()) {
//        std::cerr << "Failed to open log file\n";
//        return 1;
//    }
//    std::cout.rdbuf(logFile.rdbuf());
//    std::cerr.rdbuf(logFile.rdbuf());

    std::cout << "--------------------Program started--------------------\n";


    time_t now = time(0);
    tm* ltm = localtime(&now);
    // print various components of tm structure.
/*
    std::cout << "Year:" << 1900 + ltm->tm_year<<std::endl;
    std::cout << "Month: "<< 1 + ltm->tm_mon<< std::endl;
    std::cout << "Day: "<< ltm->tm_mday << std::endl;
    std::cout << "Time: "<< 5+ltm->tm_hour << ":";
    std::cout << 30+ltm->tm_min << ":";
    std::cout << ltm->tm_sec << std::endl;
//*/
    // std::string outputFileName = "C:\\Users\\User\\Desktop\\Sklad_";
    std::string outputFileName = "outputFileName_";
    outputFileName += std::to_string(ltm->tm_hour);
    outputFileName += ".";
    outputFileName += std::to_string(ltm->tm_min);
    outputFileName += "_";
    outputFileName += std::to_string(ltm->tm_mday);
    outputFileName += ".";
    outputFileName += std::to_string(1 + ltm->tm_mon);
    outputFileName += ".";
    outputFileName += std::to_string(1900 + ltm->tm_year);
    outputFileName += ".txt";
    std::cout << outputFileName << std::endl;

    // std::string Axis1Filename = "C:\\Users\\User\\Desktop\\Sklad1Axis_";
    std::string Axis1Filename = "Axis1Filename_";
    Axis1Filename += std::to_string(ltm->tm_hour);
    Axis1Filename += ".";
    Axis1Filename += std::to_string(ltm->tm_min);
    Axis1Filename += "_";
    Axis1Filename += std::to_string(ltm->tm_mday);
    Axis1Filename += ".";
    Axis1Filename += std::to_string(1 + ltm->tm_mon);
    Axis1Filename += ".";
    Axis1Filename += std::to_string(1900 + ltm->tm_year);
    Axis1Filename += ".csv";
    std::cout << Axis1Filename << std::endl;

    std::cout << "Statred, Version "<< __DATE__ << std::endl;


    // double odoOfset = 0.;
    // //*
    // std::ifstream odoSetup;
    // odoSetup.open(argv[3]);
    // std::stringstream odossLine;
    // std::string odoLine;
    // std::string trash;
    // int odocounter = 0;
    // char odosensor[4];
    // double odoDist;
    // std::cout << argv[1] << std::endl;
    // std::cout << argv[2] << std::endl;
    // std::cout << argv[3] << std::endl;

    //----
    double odoOfset;
    //*
    std::ifstream odoSetup;
    odoSetup.open(argv[3]);
    std::stringstream odossLine;
    std::string odoLine;
    std::string trash;
    int odocounter = 0;
    char odosensor[15];
    double odoDist;
    //----

    //conf params

    FullConfig config;
    config.init();


    //_________________________________________________________________________________




    std::cout << "poisk sensora" << std::endl;
    std::optional<double> sensor_1_pos  {};
    std::optional<double> sensor_2_pos  {};
    std::optional<double> sensor_3_pos  {};
    std::optional<double> odoOffset_opt {};
    std::optional<double> magicWheelOpt {};



    while (std::getline(odoSetup, odoLine))
    {

        // std::cout << "in while loop" << std::endl;

        odocounter++;
        odossLine << odoLine;

        //std::cout << odoLine <<std::endl;
        // odosensor[0] = 'd';
        // odosensor[1] = 'e';
        // odosensor[2] = 'a';
        // odosensor[3] = 'd';

        odossLine >> trash >> trash >> trash >> trash >> odosensor >> odoDist; // TODO : AAAAAA odosensor is kinda Dead/undefined its corrupted at the end =(

        // std::cout <<"\n"
        // << odosensor[0]
        // << odosensor[1]
        // << odosensor[2]
        // << odosensor[3] << std::endl  ;

        /*
        0.92
        283.596
        555.304
        */
        if (odosensor[0] == '0' && !sensor_1_pos)
        {
            sensor_1_pos = - odoDist;
            if(!odoOffset_opt) odoOffset_opt = -config.sensor1 - odoDist;
            // odoOfset = -config.sensor1 - odoDist;
            // break;
        }
        if (odosensor[1] == '0' && !sensor_2_pos)
        {
            sensor_2_pos = - odoDist;
            if(!odoOffset_opt) odoOffset_opt = -config.sensor2 - odoDist;
        }
        if (odosensor[2] == '0' && !sensor_3_pos)
        {
            sensor_3_pos = - odoDist;
            if(!odoOffset_opt) odoOffset_opt = -config.sensor3 - odoDist;
        }
        std::stringstream().swap(odossLine);
    }

    //odoOfset *= -1; //hotfix
    // std::cout << "sensor najden, sdvig = " << odoOfset << std::endl;
    // std::cout << "line = " << odocounter << std::endl;

    odoSetup.close();


    if(!odoOffset_opt){
        std::cout << "ERROR : no odometr sensor data found !" << std::endl;
        return 0;
    }

    odoOfset = odoOffset_opt.value();

    std::cout << "odometr offset = " << odoOfset << std::endl;

    if(sensor_1_pos&&sensor_3_pos){
        std::cout << "found combination of 1 and 3 in sensors" << std::endl;
        std::cout << "DEBUG:" << std::endl;
        std::cout << "sensor_1 = " << sensor_1_pos.value() << std::endl;
        std::cout << "sensor_3 = " << sensor_3_pos.value() << std::endl;
        std::cout << "sensor_1_conf =  = " << config.sensor1 << std::endl;
        std::cout << "sensor_3_conf =  = " << config.sensor3 << std::endl;



        magicWheelOpt = (config.sensor3 - config.sensor1)/(sensor_3_pos.value() - sensor_1_pos.value());
    }else if(sensor_1_pos&&sensor_2_pos){
        std::cout << "found combination of 1 and 2 in sensors" << std::endl;
        magicWheelOpt = (config.sensor2 - config.sensor1)/(sensor_2_pos.value() - sensor_1_pos.value());
    }else if(sensor_2_pos&&sensor_3_pos){
        std::cout << "found combination of 2 and 3 in sensors" << std::endl;
        magicWheelOpt = (config.sensor3 - config.sensor2)/(sensor_3_pos.value() - sensor_2_pos.value());
    }

    if(magicWheelOpt){
        std::cout << "found magicWheel param from differense in sensors, magicWheel = " << magicWheelOpt.value() << std::endl;
        config.conf.conf.pcapParams.magicWheel = magicWheelOpt.value();
        config.conf2.conf.pcapParams.magicWheel = magicWheelOpt.value();
    }


//_____
    std::cout << "obrabotka dannyh s pervogo lidara" << std::endl;
    OdometerReader odor1(argv[3], odoOfset);
    PcapReader pcap1(argv[1]);
    PacketProcessor processor1(odor1, config.conf);
    auto packet = pcap1.getDataPacket();

    long long pcount = -1;
    //__________________________
    //all output files here
    std::ofstream ofs1("FullWarehouseFromFirstLidar.txt");
    std::ofstream FullWarehouseFromFirstLidarRotate("FullWarehouseFromFirstLidarRotate.txt");
    std::ofstream FullWarehouseFromFirstLidarRotateShift("FullWarehouseFromFirstLidarRotateShift.txt");

    std::ofstream ofs2("FullWarehouseFromSecondLidar.txt");
    std::ofstream FullWarehouseFromSecondLidarRotate("FullWarehouseFromSecondLidarRotate.txt");
    std::ofstream FullWarehouseFromSecondLidarRotateShift("FullWarehouseFromSecondLidarRotateShift.txt");

    std::ofstream FullWarehouse("FullWarehouse.txt");
    std::ofstream FullWarehouseRotate("FullWarehouseRotate.txt");

    std::ofstream Sklad1Cloud("Sklad1Cloud.txt");
    std::ofstream Sklad2Cloud("Sklad2Cloud.txt");

    std::ofstream surveyorCloud("surveyorCloud.txt");
    //__________________________
    rotationUnit fromFirstLidarToFullWarehouse(config.FirstLidarBeta, config.FirstLidarAlfa, config.FirstLidarGamma);
    rotationUnit fromSecondLidarToFullWarehouse(config.SecondLidarBeta, config.SecondLidarAlfa, config.SecondLidarGamma);
    rotationUnit fromFullWarehouseToSurveyor(config.SurveyorBeta, config.SurveyorAlfa, config.SurveyorGamma);
    //__________________________



    int axisX;
    int axisY;
    double fullAxis1Volume;


    std::vector<ReflectivityAnnotatedCoordinates> zone1cloud;
    std::vector<ReflectivityAnnotatedCoordinates> zone2cloud;


    std::cout << "\n" << std::endl;
    while (pcap1.success && !odor1.end)
    {
        packet = pcap1.getDataPacket();
        pcount++;
        if (pcount % 10000 == 0)
            std::cout << "packet " << pcount << std::endl;
        auto points = processor1.process_packet(packet);
        for (const auto& point : points) {
            ofs1 << std::setprecision(8) << std::fixed << point.UTMX << " " << point.UTMY << " " << point.UTMZ << " " << +point.reflectivity << "\n";
            //time to do ALL coordinate operations
            double xx, yy, zz;
            xx = point.UTMX;
            yy = point.UTMY;
            zz = point.UTMZ;
            coordinateRotate(xx, yy, zz, fromFirstLidarToFullWarehouse);
            FullWarehouseFromFirstLidarRotate << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";
            coordinateShift(xx, yy, zz, config.FirstLidarX, config.FirstLidarY, config.FirstLidarZ);
            FullWarehouseFromFirstLidarRotateShift << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";

            FullWarehouse << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";

            if (coordinateCut(xx, yy, zz, config.cut1Xlow, config.cut1Xhigh, config.cut1Ylow, config.cut1Yhigh, config.cut1Zlow, config.cut1Zhigh)){
                Sklad1Cloud << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";
                zone1cloud.push_back({xx, yy, zz, point.reflectivity});
            }
            if (coordinateCut(xx, yy, zz, config.cut2Xlow, config.cut2Xhigh, config.cut2Ylow, config.cut2Yhigh, config.cut2Zlow, config.cut2Zhigh)){
                Sklad2Cloud << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";
                zone2cloud.push_back({xx, yy, zz, point.reflectivity});
            }
            coordinateRotate(xx, yy, zz, fromFullWarehouseToSurveyor);
            FullWarehouseRotate << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";
            coordinateShift(xx, yy, zz, config.SurveyorX, config.SurveyorY, config.SurveyorZ);
            surveyorCloud << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";
        }
    }

    ofs1.close();

    std::cout << "\nobrabotka dannyh s pervogo lidara zavershena" << std::endl;

    odor1.close();

    //_____________________
//*
    PcapReader pcap2(argv[2]);
    OdometerReader odor2(argv[3], odoOfset);
    PacketProcessor processor2(odor2, config.conf2);
    packet = pcap2.getDataPacket();
    pcount = -1;
    std::cout << "obrabotka dannyh s vtorogo lidara" << std::endl;

    while (pcap2.success && !odor2.end){
        packet = pcap2.getDataPacket();
        pcount++;
        if (pcount % 10000 == 0)
            std::cout << "packet " << pcount << std::endl;
        auto points = processor2.process_packet(packet);
        for (const auto& point : points) {
            ofs2 << std::setprecision(8) << std::fixed << point.UTMX << " " << point.UTMY << " " << point.UTMZ << " " << +point.reflectivity << "\n";
            //time to do ALL coordinate operations
            double xx, yy, zz;
            xx = point.UTMX;
            yy = point.UTMY;
            zz = point.UTMZ;
            // coordinateRotate(xx, yy, zz, fromFirstLidarToFullWarehouse);
            coordinateRotate(xx, yy, zz, fromSecondLidarToFullWarehouse);
            FullWarehouseFromSecondLidarRotate << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";
            coordinateShift(xx, yy, zz, config.SecondLidarX, config.SecondLidarY, config.SecondLidarZ);
            FullWarehouseFromSecondLidarRotateShift << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";

            FullWarehouse << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";

            if (coordinateCut(xx, yy, zz, config.cut1Xlow, config.cut1Xhigh, config.cut1Ylow, config.cut1Yhigh, config.cut1Zlow, config.cut1Zhigh)){
                Sklad1Cloud << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";
                zone1cloud.push_back({xx, yy, zz, point.reflectivity});
            }
            if (coordinateCut(xx, yy, zz, config.cut2Xlow, config.cut2Xhigh, config.cut2Ylow, config.cut2Yhigh, config.cut2Zlow, config.cut2Zhigh)){
                Sklad2Cloud << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";
                zone2cloud.push_back({xx, yy, zz, point.reflectivity});
            }

            coordinateRotate(xx, yy, zz, fromFullWarehouseToSurveyor);
            FullWarehouseRotate << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";
            coordinateShift(xx, yy, zz, config.SurveyorX, config.SurveyorY, config.SurveyorZ);
            surveyorCloud << std::setprecision(8) << std::fixed << xx << " " << yy << " " << zz << " " << +point.reflectivity << "\n";
        }
    }
    ofs2.close();
    odor2.close();
    std::cout << "\nobrabotka dannyh s vtorogo lidara zavershena" << std::endl;

    ofs1.close();
    FullWarehouseFromFirstLidarRotate.close();
    FullWarehouseFromFirstLidarRotateShift.close();
    ofs2.close();
    FullWarehouseFromSecondLidarRotate.close();
    FullWarehouseFromSecondLidarRotateShift.close();

// **ЗАКРОЕМ** главный файл облака
    FullWarehouse.close();
    FullWarehouseRotate.close();

// и всё остальное, если нужно
    Sklad1Cloud.close();
    Sklad2Cloud.close();
    surveyorCloud.close();

    // Вращаем X↔Y у базовых поверхностей и сохраняем под новым именем с суффиксом "_rotate"
    auto rotate_surface_file = [&](const std::string& input_fname) {
        // 1) читаем оригинальный файл
        auto pts = load_surface(input_fname);
        // 2) меняем X↔Y
        swap_xy(pts);
        // 3) формируем имя выходного файла: пример "south_base_surface_rotate.txt"
        auto dot = input_fname.rfind('.');
        std::string out_fname
                = input_fname.substr(0, dot)
                  + "_rotate"
                  + input_fname.substr(dot);
        // 4) сохраняем
        std::ofstream out(out_fname);
        for (auto &p : pts) out
                    << p[0] << ' '
                    << p[1] << ' '
                    << p[2] << '\n';
    };

    // Повёрнутые копии
    rotate_surface_file("south_base_surface.txt");
    rotate_surface_file("north_base_surface.txt");

    calculate_volumes();
    merge_zone_blocks("filling");
    merge_zone_blocks("raw");
    merge_zone_blocks("raw_surface");
    merge_zone_blocks("medium");
    merge_zone_blocks("interpolation");

    return 0;
}

