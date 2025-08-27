#ifndef VOLUME_TOOLKIT_FILE_GUARD
#define VOLUME_TOOLKIT_FILE_GUARD

#include "PacketProcessor.hpp"

#include <functional>
#include <vector>
#include <cmath>
#include <algorithm>
#include <stack>
// #include "cloudVolume.hpp"


struct GridArgs{
    double gridStep;
    double groundLevel;
    double xLow;
    double xHigh;
    double yLow;
    double yHigh;
};

struct gridPoint{
    double area;
    double height;
    double x;
    double y;
};

std::vector<std::vector<gridPoint>> generateVolumeGrid(const std::vector<ReflectivityAnnotatedCoordinates> &cloud, GridArgs gArgs){

    size_t xNum, yNum;
    xNum = std::ceil((gArgs.xHigh - gArgs.xLow) / gArgs.gridStep) + 1;
    yNum = std::ceil((gArgs.yHigh - gArgs.yLow) / gArgs.gridStep) + 1;

    std::vector<std::vector<size_t>> pointsInArea(xNum, std::vector<size_t>(yNum, 0));
    std::vector<std::vector<gridPoint>> resultGrid(xNum, std::vector<gridPoint>(yNum, {1., 0.}));

    for(size_t i = 0; i < xNum; i++){
        for(size_t k = 0; k < yNum; k++){
            if(i < (xNum-1)){
                resultGrid[i][k].area *= gArgs.gridStep;
                resultGrid[i][k].x = gArgs.gridStep * (i + 0.5)  +  gArgs.xLow;
            }else{
                resultGrid[i][k].area *= (gArgs.xHigh - gArgs.xLow) - i * gArgs.gridStep;
                resultGrid[i][k].x = (gArgs.xHigh - gArgs.xLow + i * gArgs.gridStep) * 0.5  +  gArgs.xLow;
            }
            if(k < (yNum-1)){
                resultGrid[i][k].area *= gArgs.gridStep;
                resultGrid[i][k].y = gArgs.gridStep * (k + 0.5)  +  gArgs.yLow;
            }else{
                resultGrid[i][k].area *= (gArgs.yHigh - gArgs.yLow) - i * gArgs.gridStep;
                resultGrid[i][k].y = (gArgs.yHigh - gArgs.yLow + i * gArgs.gridStep) * 0.5  +  gArgs.yLow;
            }
        }
    }

    for(const auto& p : cloud){
        if(
            (p.UTMX != std::clamp(p.UTMX, gArgs.xLow, gArgs.xHigh))||
            (p.UTMY != std::clamp(p.UTMY, gArgs.yLow, gArgs.yHigh))
        ){
            std::cerr << "\n[generateVolumeGrid] OUT OF BOUNDS ERROR : Point ("<<p.UTMX<<"; "<<p.UTMY<<") in volume function is not within GridArgs zone !\n";
            continue;
        }

        size_t x_index = std::ceil((p.UTMX - gArgs.xLow) / gArgs.gridStep);
        size_t y_index = std::ceil((p.UTMY - gArgs.yLow) / gArgs.gridStep);

        pointsInArea[x_index][y_index]++;
        resultGrid[x_index][y_index].height += p.UTMZ - gArgs.groundLevel;
    }

    for(size_t i = 0; i < pointsInArea.size(); i++){
        for(size_t k = 0; k < pointsInArea[i].size(); k++){
            if(pointsInArea[i][k] == 0)
                resultGrid[i][k].height = -1;
            else
                resultGrid[i][k].height /= static_cast<double>(pointsInArea[i][k]);
        }
    }

    return resultGrid;
}

void interpolateGrid (std::vector<std::vector<gridPoint>> &grid){
    size_t xl, xh, yl, yh;
    bool xlb, xhb, ylb, yhb;
    struct interFix{
        size_t x;
        size_t y;
        double val;
    };
    std::stack<interFix> fixStack;
    //TODO:(tkemper) remake/add diagonals
    for(size_t i = 0; i < grid.size(); i++){
        for(size_t k = 0; k < grid[i].size(); k++){
            if(grid[i][k].height >= 0.) continue;
            interFix fix{i, k, 0.};
            xlb = false;
            xhb = false;
            ylb = false;
            yhb = false;
            xl = i;
            xh = i;
            yl = k;
            yh = k;
            for(; xl-- > 0;){
                if(grid[xl][k].height >= 0.){
                    xlb = true;
                    fix.val += grid[xl][k].height;
                    break;
                }
            }
            for(; xh < grid.size(); xh++){
                if(grid[xh][k].height >= 0.){
                    xhb = true;
                    fix.val += grid[xh][k].height;
                    break;
                }
            }
            for(; yl-- > 0;){
                if(grid[i][yl].height >= 0.){
                    ylb = true;
                    fix.val += grid[i][yl].height;
                    break;
                }
            }
            for(; yh < grid.size(); yh++){
                if(grid[i][yh].height >= 0.){
                    yhb = true;
                    fix.val += grid[i][yh].height;
                    break;
                }
            }
            int numOfPoints = static_cast<int>(xlb) + static_cast<int>(xhb) + static_cast<int>(ylb) + static_cast<int>(yhb);
            if(numOfPoints) fix.val /= static_cast<double>(numOfPoints);
            else std::cerr << "\nERROR: area in grid["<<i<<"]["<<k<<"] has no neighbors for interpolation\n";
            fixStack.push(fix);
        }
    }
    while(!fixStack.empty()){
        auto fix = fixStack.top();
        grid[fix.x][fix.y].height = fix.val;
        fixStack.pop();
    }
}

double getFullVolume(std::vector<std::vector<gridPoint>> &grid, double magicVolume){
    double ans = 0.;
    for(size_t i = 0; i < grid.size(); i++){
        for(size_t k = 0; k < grid[i].size(); k++){
            ans += grid[i][k].height * grid[i][k].area;
        }
    }
    return ans - magicVolume;
}

struct StackPileAxisArgs{
    std::vector<std::vector<double>> magicVolume;
    std::function<std::pair<size_t, size_t> (double x, double y)> axisCalc;
};

std::vector<std::vector<double>> getAxisVolumes(std::vector<std::vector<gridPoint>> &grid, StackPileAxisArgs sArgs){
    std::cout << "[DEBUG] magicVolume size: " << sArgs.magicVolume.size() << " x " << sArgs.magicVolume[0].size() << std::endl;
    std::vector<std::vector<int>> gridCounter(sArgs.magicVolume.size(), std::vector<int>(sArgs.magicVolume[0].size(), 0));
    std::vector<std::vector<double>> ans(sArgs.magicVolume.size(), std::vector<double>(sArgs.magicVolume[0].size(), 0.));

    std::cout << "\nDEBUG:"
    << "\ngrid.size() = " << grid.size()
    << "\ngrid[0].size() = " << grid[0].size()
    << "\nsArgs.magicVolume.size() = " << sArgs.magicVolume.size()
    << "\nsArgs.magicVolume[0].size() = " << sArgs.magicVolume[0].size()
    << std::endl;

    for(size_t i = 0; i < grid.size(); i++){
        for(size_t k = 0; k < grid[i].size(); k++){
            // std::cout << "\ni = " << i 
            // << "\nk = " << k << std::endl;
            // std::cout << "[axisCalc] grid(" << i << "," << k << ") at (" << grid[i][k].x << ", " << grid[i][k].y << ") → ";
            size_t x, y;
            std::tie(x, y) = sArgs.axisCalc(grid[i][k].x, grid[i][k].y);
            // std::cout << "bin(" << x << "," << y << ") area = " << grid[i][k].area << ", height = " << grid[i][k].height << std::endl;

            // std::cout << "\nx = " << x 
            // << "\ny = " << y << std::endl;

            ans[x][y] += grid[i][k].height * grid[i][k].area;
        }
    }
    std::cout << "\nDEBUG2" << std::endl;
    for(size_t i = 0; i < ans.size(); i++){
        for(size_t k = 0; k < ans[i].size(); k++){
            // std::cout << "\nxx = " << i << std::endl;
            // std::cout << "yy = " << k << std::endl;
            std::cout << "[DEBUG] raw vol[" << i << "][" << k << "] = " << ans[i][k] << ", magic = " << sArgs.magicVolume[i][k] << std::endl;

            ans[i][k] -= sArgs.magicVolume[i][k];
        }
    }

    std::cout << "[SUMMARY] Объёмы по осям:" << std::endl;
    for (size_t i = 0; i < ans.size(); i++) {
        for (size_t j = 0; j < ans[i].size(); j++) {
            std::cout << "volume[" << i << "][" << j << "] = " << ans[i][j] << std::endl;
        }
    }

    return ans;
}

void recalculateStackPileMagicVolume(std::vector<std::vector<double>> &stackMagicVolume, double fullMagicVolume){
    double sSum = 0;
    for(size_t i = 0; i < stackMagicVolume.size(); i++){
        for(size_t k = 0; k < stackMagicVolume[i].size(); k++){
            sSum += stackMagicVolume[i][k];
        }
    }
    double factor = fullMagicVolume / sSum;
    for(size_t i = 0; i < stackMagicVolume.size(); i++){
        for(size_t k = 0; k < stackMagicVolume[i].size(); k++){
            stackMagicVolume[i][k] *= factor;
        }
    }
}

template<typename T>
std::vector<std::vector<T>> transposeVec(std::vector<std::vector<T>> vec){
    std::vector<std::vector<T>> ans(vec[0].size(), std::vector<T>(vec.size()));
    for(size_t i = 0; i < vec.size(); i++){
        for(size_t k = 0; k < vec[i].size(); k++){
            ans[k][i] = vec[i][k];
        }
    }
    return ans;
}


#endif//VOLUME_TOOLKIT_FILE_GUARD