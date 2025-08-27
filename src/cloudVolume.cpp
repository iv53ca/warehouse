/**
 * @file cloudVolume.cpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief [temporary] definition of functions for calculation of point cloud volume
 * @version 0.1
 * @date 03-11-2022
 * 
 * @copyright Copyright (c) 2022 Luftera
 * 
 * @todo change the way volume is calculated [03-11-2022]
 * @todo make it pretyer [03-11-2022]
 */

#include "cloudVolume.hpp"
#include <sstream>
#include <fstream>
#include <iostream>
#include <math.h>
#include <iomanip>


double getCloudVolume(
                        std::string cloudFilename,
                        double gridStep,
                        double lowX,
                        double lowY,
                        double lowZ,
                        double highX,
                        double highY,
                        double highZ,
                        bool linearInterpFlag,
                        std::string debugFileName,
                        int skladIndex, //временное решение
                        std::string AxisFileName, // ещё более временное решение
                        double inputMagicVolume // последнее проклятое решение
                    )
{
    std::ifstream input(cloudFilename); //файл с кучей
    std::string line;
    std::stringstream sstream;

    //in case of debug
    std::ofstream outputFile;
    bool debugBool = debugFileName != "NULL";

    double x;
    double y;
    double z;
    int counter = 0;

    double xLenth = highX - lowX;
    double yLenth = highY - lowY;

    int xnumber = trunc(xLenth / gridStep) + 1;
    int ynumber = trunc(yLenth / gridStep) + 1;
    
    unsigned int zeroSpots = 0;
    
    areaPoint ** ap = new areaPoint* [xnumber]; // двумерный массив для хранения информации о сетке
    for (int i = 0 ; i < xnumber; i++)
    {
        ap[i] = new areaPoint [ynumber];
    }
    
    for(int i = 0; i < xnumber; i++) // установка площадей для участков сетки (решает проблемы крайних и угловых значений)
    {
        for(int g = 0; g < ynumber; g++)
        {
            if(i < (xnumber-1))
            {
                if(g < (ynumber-1))
                {
                    ap[i][g].area = gridStep * gridStep;
                }else{
                    ap[i][g].area = gridStep * (yLenth - g*gridStep);
                }
            }else{
                if(g < (ynumber-1))
                {
                    ap[i][g].area = (xLenth - i*gridStep) * gridStep;
                }else{
                    ap[i][g].area = (xLenth - i*gridStep) * (yLenth - g*gridStep);
                }
            }
        }
    }

    unsigned long long pointCounter = 0;

    while(std::getline(input, line)) // читаем файл
    {
        pointCounter++;
            sstream << line;
            
            sstream >> x >> y >> z;
        
        if(((int)trunc((x - lowX) / gridStep) > (xnumber-1))||((int)trunc((y - lowY) / gridStep) > (ynumber-1))) // проверка на ошибки
        {
            
            std::cout << "ERR : " << x - lowX << ' ' << y - lowY ;
            while(true){}
        }
        
        ap[(int)trunc((x - lowX) / gridStep)][(int)trunc((y - lowY) / gridStep)].high += z - lowZ;
        ap[(int)trunc((x- lowX) / gridStep)][(int)trunc((y - lowY) / gridStep)].points++;
        
        std::stringstream().swap(sstream);
    }

    for(int i = 0; i < xnumber; i++) // усредняем высоту
    {
        for(int g = 0; g < ynumber; g++)
        {
            if(ap[i][g].points > 0)
            {
                ap[i][g].high = ap[i][g].high / ap[i][g].points;
                ap[i][g].points = 1;
            }else{
                if((i < (xnumber - 1))&&(g < (ynumber - 1))) zeroSpots++;
            }
        }
    }
    
    if (linearInterpFlag) // линейная интерполяция высот по ближайшим соседям х оси и ближайшим соседям y оси
    {
        int xl, xh, yl, yh;
        double zx, zy;
        std::cout << "DEBUG: xnumber = " << xnumber << "\tynumber = " << ynumber << std::endl;

        for (int i = 0; i < xnumber; i++)
        {
            for (int j = 0; j < ynumber; j++)
            {
                if (ap[i][j].points == 0)
                {
                    //std::cout << "DEBUG: i = " << i << "\tj = " << j << std::endl;
                    // if ((i == 4280) && (j == 111))
                    // {
                    //     //std::cout << "fuck";
                    //     std::cout << "ERR";

                    // }
                    for (xl = i; xl >= 0; xl--) //находим не пустого соседа снизу по Х
                    {
                        if (ap[xl][j].points != 0) break;
                    }

                    for (xh = i; xh < xnumber; xh++) //находим не пустого соседа сверху по Х
                    {
                        if (ap[xh][j].points != 0) break;
                    }

                    for (yl = j; yl >= 0; yl--) //находим не пустого соседа снизу по Y
                    {
                        if (ap[i][yl].points != 0) break;
                    }

                    for (yh = j; yh < ynumber; yh++) //находим не пустого соседа сверху по Y
                    {
                        if (ap[i][yh].points != 0) break;
                    }

                    if (xl == -1)
                    {
                        xl++;
                        if (xh == xnumber)
                        {
                            xh--;
                            zx = -1000;
                        }
                        else
                        {
                            zx = ap[xh][j].high;
                        }
                    }
                    else
                    {
                        if (xh == xnumber)
                        {
                            xh--;
                            zx = ap[xl][j].high;
                        }
                        else
                        {
                            zx = ap[xl][j].high + ((ap[xh][j].high - ap[xl][j].high) * (double(i - xl) / (xh - xl)));
                        }
                    }



                    if (yl == -1)
                    {
                        if (yh == ynumber)
                        {
                            zy = -1000;
                        }
                        else
                        {
                            zy = ap[i][yh].high;
                        }
                    }
                    else
                    {
                        if (yh == ynumber)
                        {
                            zy = ap[i][yl].high;
                        }
                        else
                        {
                            zy = ap[i][yl].high + ((ap[i][yh].high - ap[i][yl].high) * (double(j - yl) / (yh - yl)));
                        }
                    }

                    if (zx < -999)
                    {
                        if (zy < -999)
                        {
                            //nothing
                        }
                        else
                        {
                            ap[i][j].high = zy;
                        }
                    }
                    else
                    {
                        if (zy < -999)
                        {
                            ap[i][j].high = zx;
                        }
                        else
                        {
                            ap[i][j].high = (zx + zy) / 2.;
                        }
                    }

                }
            }
        }
    }

    double volume = 0.; // итоговый подсчёт объёма
    for(int i = 0; i < xnumber; i++)
    {
        for(int g = 0; g < ynumber; g++)
        {
            volume += ap[i][g].high * ap[i][g].area;
        }
    }

    if (debugBool) //результаты облака
    {
        std::cout << "making Debug Volume Cloud, cloud name is : " << debugFileName << std::endl;

        outputFile.open(debugFileName);
        for (size_t i = 0; i < xnumber; i++)
        {
            for (size_t j = 0; j < ynumber; j++)
            {

                if (i < (xnumber - 1)) // 4 сценария от положения области (в основной зоне, два краевых, один угловой)
                {
                    if (j < (ynumber - 1)) // основная зона
                    {
                        x = (i + 0.5) * gridStep;
                        y = (j + 0.5) * gridStep;
                    }
                    else { // краевая по оси y зона
                        x = (i + 0.5) * gridStep;
                        y = j * gridStep + (yLenth - j * gridStep) * 0.5;
                    }
                }
                else {
                    if (j < (ynumber - 1)) //краевая по оси x зона
                    {
                        x = i * gridStep + (xLenth - i * gridStep) * 0.5;
                        y = (j + 0.5) * gridStep;
                    }
                    else { //угловой случай (он такой один)
                        x = i * gridStep + (xLenth - i * gridStep) * 0.5;
                        y = j * gridStep + (yLenth - j * gridStep) * 0.5;
                    }
                }

                outputFile << std::setprecision(8) << std::fixed << x + lowX << " " << y + lowY << " " << ap[i][j].high + lowZ << " " << ap[i][j].points << "\n";

            }
        }
        outputFile.close();
        std::cout << "Finished Debug Volume Cloud, cloud name is : " << debugFileName << std::endl;
    }



    if (skladIndex == (int)1) //расчёт объёма осей первого склада
    {
        double axis_magic_volume[36][3];


        axis_magic_volume[17 - 17][1 - 1] = 412.616;
        axis_magic_volume[17 - 17][2 - 1] = 346.562;
        axis_magic_volume[17 - 17][3 - 1] = 280.014;
        axis_magic_volume[18 - 17][1 - 1] = 444.37 ;
        axis_magic_volume[18 - 17][2 - 1] = 367.587;
        axis_magic_volume[18 - 17][3 - 1] = 302.325;
        axis_magic_volume[19 - 17][1 - 1] = 445.182;
        axis_magic_volume[19 - 17][2 - 1] = 371.068;
        axis_magic_volume[19 - 17][3 - 1] = 305.043;
        axis_magic_volume[20 - 17][1 - 1] = 448.441;
        axis_magic_volume[20 - 17][2 - 1] = 376.555;
        axis_magic_volume[20 - 17][3 - 1] = 303.063;
        axis_magic_volume[21 - 17][1 - 1] = 449.624;
        axis_magic_volume[21 - 17][2 - 1] = 378.168;
        axis_magic_volume[21 - 17][3 - 1] = 304.382;
        axis_magic_volume[22 - 17][1 - 1] = 451.975;
        axis_magic_volume[22 - 17][2 - 1] = 379.807;
        axis_magic_volume[22 - 17][3 - 1] = 307.184;
        axis_magic_volume[23 - 17][1 - 1] = 448.933;
        axis_magic_volume[23 - 17][2 - 1] = 381.47 ;
        axis_magic_volume[23 - 17][3 - 1] = 310.343;
        axis_magic_volume[24 - 17][1 - 1] = 449.214;
        axis_magic_volume[24 - 17][2 - 1] = 380.684;
        axis_magic_volume[24 - 17][3 - 1] = 310.659;
        axis_magic_volume[25 - 17][1 - 1] = 443.496;
        axis_magic_volume[25 - 17][2 - 1] = 375.372;
        axis_magic_volume[25 - 17][3 - 1] = 307.309;
        axis_magic_volume[26 - 17][1 - 1] = 442.451;
        axis_magic_volume[26 - 17][2 - 1] = 373.569;
        axis_magic_volume[26 - 17][3 - 1] = 308.478;
        axis_magic_volume[27 - 17][1 - 1] = 440.478;
        axis_magic_volume[27 - 17][2 - 1] = 376.588;
        axis_magic_volume[27 - 17][3 - 1] = 312.279;
        axis_magic_volume[28 - 17][1 - 1] = 438.419;
        axis_magic_volume[28 - 17][2 - 1] = 382.314;
        axis_magic_volume[28 - 17][3 - 1] = 316.487;
        axis_magic_volume[29 - 17][1 - 1] = 438.27 ;
        axis_magic_volume[29 - 17][2 - 1] = 384.694;
        axis_magic_volume[29 - 17][3 - 1] = 318.88 ;
        axis_magic_volume[30 - 17][1 - 1] = 440.802;
        axis_magic_volume[30 - 17][2 - 1] = 382.045;
        axis_magic_volume[30 - 17][3 - 1] = 317.146;
        axis_magic_volume[31 - 17][1 - 1] = 444.369;
        axis_magic_volume[31 - 17][2 - 1] = 381.652;
        axis_magic_volume[31 - 17][3 - 1] = 320.376;
        axis_magic_volume[32 - 17][1 - 1] = 444.29 ;
        axis_magic_volume[32 - 17][2 - 1] = 381.875;
        axis_magic_volume[32 - 17][3 - 1] = 321.659;
        axis_magic_volume[33 - 17][1 - 1] = 443.656;
        axis_magic_volume[33 - 17][2 - 1] = 382.877;
        axis_magic_volume[33 - 17][3 - 1] = 318.666;
        axis_magic_volume[34 - 17][1 - 1] = 438.557;
        axis_magic_volume[34 - 17][2 - 1] = 378.447;
        axis_magic_volume[34 - 17][3 - 1] = 316.974;
        axis_magic_volume[35 - 17][1 - 1] = 425.163;
        axis_magic_volume[35 - 17][2 - 1] = 378.154;
        axis_magic_volume[35 - 17][3 - 1] = 370.102;
        axis_magic_volume[36 - 17][1 - 1] = 429.509;
        axis_magic_volume[36 - 17][2 - 1] = 398.46 ;
        axis_magic_volume[36 - 17][3 - 1] = 410.492;
        axis_magic_volume[37 - 17][1 - 1] = 438.349;
        axis_magic_volume[37 - 17][2 - 1] = 386.11 ;
        axis_magic_volume[37 - 17][3 - 1] = 325.125;
        axis_magic_volume[38 - 17][1 - 1] = 446.755;
        axis_magic_volume[38 - 17][2 - 1] = 385.121;
        axis_magic_volume[38 - 17][3 - 1] = 318.788;
        axis_magic_volume[39 - 17][1 - 1] = 447.324;
        axis_magic_volume[39 - 17][2 - 1] = 383.306;
        axis_magic_volume[39 - 17][3 - 1] = 325.34 ;
        axis_magic_volume[40 - 17][1 - 1] = 447.337;
        axis_magic_volume[40 - 17][2 - 1] = 386.084;
        axis_magic_volume[40 - 17][3 - 1] = 326.115;
        axis_magic_volume[41 - 17][1 - 1] = 447.277;
        axis_magic_volume[41 - 17][2 - 1] = 387.25 ;
        axis_magic_volume[41 - 17][3 - 1] = 324.936;
        axis_magic_volume[42 - 17][1 - 1] = 451.196;
        axis_magic_volume[42 - 17][2 - 1] = 385.367;
        axis_magic_volume[42 - 17][3 - 1] = 319.188;
        axis_magic_volume[43 - 17][1 - 1] = 450.89 ;
        axis_magic_volume[43 - 17][2 - 1] = 383.302;
        axis_magic_volume[43 - 17][3 - 1] = 319.518;
        axis_magic_volume[44 - 17][1 - 1] = 449.079;
        axis_magic_volume[44 - 17][2 - 1] = 382.969;
        axis_magic_volume[44 - 17][3 - 1] = 320.477;
        axis_magic_volume[45 - 17][1 - 1] = 449.075;
        axis_magic_volume[45 - 17][2 - 1] = 384.891;
        axis_magic_volume[45 - 17][3 - 1] = 320.094;
        axis_magic_volume[46 - 17][1 - 1] = 450.222;
        axis_magic_volume[46 - 17][2 - 1] = 384.014;
        axis_magic_volume[46 - 17][3 - 1] = 318.535;
        axis_magic_volume[47 - 17][1 - 1] = 451.137;
        axis_magic_volume[47 - 17][2 - 1] = 382.664;
        axis_magic_volume[47 - 17][3 - 1] = 315.846;
        axis_magic_volume[48 - 17][1 - 1] = 456.11 ;
        axis_magic_volume[48 - 17][2 - 1] = 383.948;
        axis_magic_volume[48 - 17][3 - 1] = 321.107;
        axis_magic_volume[49 - 17][1 - 1] = 446.984;
        axis_magic_volume[49 - 17][2 - 1] = 384.073;
        axis_magic_volume[49 - 17][3 - 1] = 320.973;
        axis_magic_volume[50 - 17][1 - 1] = 451.005;
        axis_magic_volume[50 - 17][2 - 1] = 390.755;
        axis_magic_volume[50 - 17][3 - 1] = 316.437;
        axis_magic_volume[51 - 17][1 - 1] = 451.029;
        axis_magic_volume[51 - 17][2 - 1] = 386.697;
        axis_magic_volume[51 - 17][3 - 1] = 316.64 ;
        axis_magic_volume[52 - 17][1 - 1] = 418.188;
        axis_magic_volume[52 - 17][2 - 1] = 356.855;
        axis_magic_volume[52 - 17][3 - 1] = 295.896;

        double sklad1MagicVolume = 41155.3;


        sklad1MagicVolume = 0.;

        for(int i = 0; i < 36; i++)
        {
            for(int k = 0; k < 3; k++)
            {
                sklad1MagicVolume += axis_magic_volume[i][k];
            }
        }

        //std::cout << "\nDEBUG FULL MAGIC VOLUME = " << sklad1MagicVolume << std::endl;

        for(int i = 0; i < 36; i++)
        {
            for(int k = 0; k < 3; k++)
            {
                axis_magic_volume[i][k] /= sklad1MagicVolume;
                axis_magic_volume[i][k] *= inputMagicVolume;
            }
        }




        std::ofstream axis_1_Volume("axis_1_Volume.txt");

        bool axisFlag;

        //unsigned long long pointCounter = 0;
        double Axis1Volume[52][3];
        bool Axis1VolumeFlag[52][3];
        double lostVolume = 0.;
        int Axis1VolumePointCounter[52][3];
        for (int i = 0; i < 52; i++)
        {
            for (int k = 0; k < 3; k++)
            {
                Axis1Volume[i][k] = 0.;
                Axis1VolumePointCounter[i][k] = 0;
            }
        }

        size_t axisX;
        size_t axisY;
        double fullAxis1Volume = 0;


        for (size_t i = 0; i < xnumber; i++)
        {
            for (size_t j = 0; j < ynumber; j++)
            {

                if (i < (xnumber - 1)) // 4 сценария от положения области (в основной зоне, два краевых, один угловой)
                {
                    if (j < (ynumber - 1)) // основная зона
                    {
                        x = (i + 0.5) * gridStep;
                        y = (j + 0.5) * gridStep;
                    }
                    else { // краевая по оси y зона
                        x = (i + 0.5) * gridStep;
                        y = j * gridStep + (yLenth - j * gridStep) * 0.5;
                    }
                }
                else {
                    if (j < (ynumber - 1)) //краевая по оси x зона
                    {
                        x = i * gridStep + (xLenth - i * gridStep) * 0.5;
                        y = (j + 0.5) * gridStep;
                    }
                    else { //угловой случай (он такой один)
                        x = i * gridStep + (xLenth - i * gridStep) * 0.5;
                        y = j * gridStep + (yLenth - j * gridStep) * 0.5;
                    }
                }
                
                    
                get1Axis(x + lowX, y + lowY, axisX, axisY, axisFlag);
                
                if (axisFlag)
                {
                Axis1Volume[axisX][axisY] += ap[i][j].high * ap[i][j].area;
                Axis1VolumePointCounter[axisX][axisY] += 1;
                }
                else {
                    std::cout << "ERR LOST AREA [" << i << "][" << j << "]" << std::endl;
                }
            }
        }

        
        
        for (int i = 16; i < 52; i++)
        {
            for (int k = 0; k < 3; k++)
            {
                if (Axis1VolumePointCounter[i][k] != 0)
                {
                    Axis1Volume[i][k] -= axis_magic_volume[i - 16][k];
                    if (Axis1Volume[i][k] < 0.)
                    {
                    Axis1VolumeFlag[i][k] = false;
                    lostVolume += -Axis1Volume[i][k];
                    Axis1Volume[i][k] = 0.;
                    }
                    else 
                    {
                        Axis1VolumeFlag[i][k] = true;
                    }
                    //fullAxis1Volume += Axis1Volume[i][k];
                    //cout << "volume[" << i +1<< "][" << k +1<< "] ="<< Axis1Volume[i][k] << endl;
                    //axis_1_Volume << "volume[" << i + 1 << "][" << k + 1 << "] =" << Axis1Volume[i][k] << "; total areas = " << Axis1VolumePointCounter[i][k] << "\n";
                }
                else {
                    std::cout << "volume[" << i + 1 << "][" << k + 1 << "] = ERROR" << std::endl;
                }
            }
        }

    
        double lostVolumeStep = 0;
        int goodAxisCounter = 0;
        while (lostVolume >= 0.01)
        {
            //std::cout << "\nDEBUG MSG, correctingVolume\n";
            goodAxisCounter = 0;
            for (int i = 16; i < 52; i++)
            {
                for (int k = 0; k < 3; k++)
                {
                    if (Axis1VolumeFlag[i][k] == true) goodAxisCounter++;
                }
            }
            lostVolumeStep = lostVolume / goodAxisCounter;
            lostVolume = 0.;
            for (int i = 16; i < 52; i++)
            {
                for (int k = 0; k < 3; k++)
                {
                    if (Axis1VolumeFlag[i][k] == true)
                    {
                        Axis1Volume[i][k] -= lostVolumeStep;
                        if (Axis1Volume[i][k] < 0.)
                        {
                            lostVolume += -Axis1Volume[i][k];
                            Axis1Volume[i][k] = 0.;
                            Axis1VolumeFlag[i][k] = false;
                        }
                    }
                }
            }
        }



        std::ofstream sqlFile("forSQL.tmp", std::ios_base::app);
        for (int i = 16; i < 52; i++)
        {
            for (int k = 0; k < 3; k++)
            {
                fullAxis1Volume += Axis1Volume[i][k];
                //std::cout << "volume[" << i + 1 << "][" << k + 1 << "] =" << Axis1Volume[i][k] << std::endl;
                axis_1_Volume << std::fixed << std::setprecision(2) << "southwarhouse\t" << i + 1 << "\t" << k + 1 << "\t" << Axis1Volume[i][k] << "\t2.76" <<"\t"<< Axis1Volume[i][k]*2.76 << "\n";
                sqlFile << "southwarhouse\t" << i+1 <<"\t"<< k+1 <<"\t"<< Axis1Volume[i][k] <<"\t"<< "2.76" <<"\t"<< Axis1Volume[i][k]*2.76<< "\n";
            }
        }


        //axis_1_Volume << "FULL Axis1 Volume = " << fullAxis1Volume;
        axis_1_Volume.close();

        if (AxisFileName != "NULL")
        {
            std::ofstream axis1FileExel(AxisFileName);
            for (int i = 16; i < 52; i++)
            {
                axis1FileExel << "Axis#" <<i+1<<"\t";
            }
            axis1FileExel << "\n";

            for (int k = 0; k < 3; k++)
            {
                for (int i = 16; i < 52; i++)
                {
                    axis1FileExel << Axis1Volume[i][k] << "\t";
                }
                axis1FileExel << "\n";
            }
            axis1FileExel.close();
        }
    }




    if (skladIndex == 2) 
    {
        // double axis_magic_volume[36][3];
        double axis_magic_volume[40][3];


        axis_magic_volume[0][0] = 	320.775;
        axis_magic_volume[0][1] = 	377.372;
        axis_magic_volume[0][2] = 	439.536;
        axis_magic_volume[1][0] = 	318.270;
        axis_magic_volume[1][1] = 	375.249;
        axis_magic_volume[1][2] = 	437.208;
        axis_magic_volume[2][0] = 	317.322;
        axis_magic_volume[2][1] = 	373.142;
        axis_magic_volume[2][2] = 	435.028;
        axis_magic_volume[3][0] = 	315.338;
        axis_magic_volume[3][1] = 	371.087;
        axis_magic_volume[3][2] = 	432.859;
        axis_magic_volume[4][0] = 	314.219;
        axis_magic_volume[4][1] = 	369.888;
        axis_magic_volume[4][2] = 	431.213;
        axis_magic_volume[5][0] = 	313.169;
        axis_magic_volume[5][1] = 	368.921;
        axis_magic_volume[5][2] = 	429.786;
        axis_magic_volume[6][0] = 	311.779;
        axis_magic_volume[6][1] = 	368.443;
        axis_magic_volume[6][2] = 	428.354;
        axis_magic_volume[7][0] = 	315.483;
        axis_magic_volume[7][1] = 	372.489;
        axis_magic_volume[7][2] = 	430.922;
        axis_magic_volume[8][0] = 	317.041;
        axis_magic_volume[8][1] = 	375.878;
        axis_magic_volume[8][2] = 	438.283;
        axis_magic_volume[9][0] = 	318.063;
        axis_magic_volume[9][1] = 	376.047;
        axis_magic_volume[9][2] = 	435.636;
        axis_magic_volume[10][0] =	313.232;
        axis_magic_volume[10][1] =	371.583;
        axis_magic_volume[10][2] =	433.325;
        axis_magic_volume[11][0] =	313.849;
        axis_magic_volume[11][1] =	369.329;
        axis_magic_volume[11][2] =	424.763;
        axis_magic_volume[12][0] =	320.535;
        axis_magic_volume[12][1] =	367.558;
        axis_magic_volume[12][2] =	416.392;
        axis_magic_volume[13][0] =	346.066;
        axis_magic_volume[13][1] =	361.154;
        axis_magic_volume[13][2] =	409.880;
        axis_magic_volume[14][0] =	381.488;
        axis_magic_volume[14][1] =	378.589;
        axis_magic_volume[14][2] =	409.509;
        axis_magic_volume[15][0] =	366.348;
        axis_magic_volume[15][1] =	373.142;
        axis_magic_volume[15][2] =	410.009;
        axis_magic_volume[16][0] =	333.894;
        axis_magic_volume[16][1] =	371.341;
        axis_magic_volume[16][2] =	428.752;
        axis_magic_volume[17][0] =	325.506;
        axis_magic_volume[17][1] =	382.205;
        axis_magic_volume[17][2] =	442.667;
        axis_magic_volume[18][0] =	325.380;
        axis_magic_volume[18][1] =	384.604;
        axis_magic_volume[18][2] =	446.688;
        axis_magic_volume[19][0] =	328.818;
        axis_magic_volume[19][1] =	387.038;
        axis_magic_volume[19][2] =	449.225;
        axis_magic_volume[20][0] =	328.391;
        axis_magic_volume[20][1] =	387.661;
        axis_magic_volume[20][2] =	449.884;
        axis_magic_volume[21][0] =	328.372;
        axis_magic_volume[21][1] =	387.680;
        axis_magic_volume[21][2] =	450.014;
        axis_magic_volume[22][0] =	326.605;
        axis_magic_volume[22][1] =	385.992;
        axis_magic_volume[22][2] =	448.391;
        axis_magic_volume[23][0] =	324.682;
        axis_magic_volume[23][1] =	384.552;
        axis_magic_volume[23][2] =	445.768;
        axis_magic_volume[24][0] =	324.229;
        axis_magic_volume[24][1] =	383.429;
        axis_magic_volume[24][2] =	443.125;
        axis_magic_volume[25][0] =	329.087;
        axis_magic_volume[25][1] =	383.634;
        axis_magic_volume[25][2] =	439.028;
        axis_magic_volume[26][0] =	330.325;
        axis_magic_volume[26][1] =	380.145;
        axis_magic_volume[26][2] =	432.507;
        axis_magic_volume[27][0] =	338.534;
        axis_magic_volume[27][1] =	384.616;
        axis_magic_volume[27][2] =	436.893;
        axis_magic_volume[28][0] =	331.698;
        axis_magic_volume[28][1] =	383.584;
        axis_magic_volume[28][2] =	437.733;
        axis_magic_volume[29][0] =	322.230;
        axis_magic_volume[29][1] =	383.860;
        axis_magic_volume[29][2] =	441.162;
        axis_magic_volume[30][0] =	322.166;
        axis_magic_volume[30][1] =	384.247;
        axis_magic_volume[30][2] =	443.789;
        axis_magic_volume[31][0] =	320.091;
        axis_magic_volume[31][1] =	387.427;
        axis_magic_volume[31][2] =	450.602;
        axis_magic_volume[32][0] =	318.959;
        axis_magic_volume[32][1] =	375.421;
        axis_magic_volume[32][2] =	434.210;
        axis_magic_volume[33][0] =	318.970;
        axis_magic_volume[33][1] =	376.744;
        axis_magic_volume[33][2] =	433.679;
        axis_magic_volume[34][0] =	461.795;
        axis_magic_volume[34][1] =	456.966;
        axis_magic_volume[34][2] =	457.641;
        // axis_magic_volume[35][0] =	239.912;
        // axis_magic_volume[35][1] =	231.361;
        // axis_magic_volume[35][2] =	237.189;


        axis_magic_volume[35][0] =	000.000;
        axis_magic_volume[35][1] =	000.000;
        axis_magic_volume[35][2] =	000.000;
        axis_magic_volume[36][0] =	000.000;
        axis_magic_volume[36][1] =	000.000;
        axis_magic_volume[36][2] =	000.000;
        axis_magic_volume[37][0] =	000.000;
        axis_magic_volume[37][1] =	000.000;
        axis_magic_volume[37][2] =	000.000;
        axis_magic_volume[38][0] =	000.000;
        axis_magic_volume[38][1] =	000.000;
        axis_magic_volume[38][2] =	000.000;
        axis_magic_volume[39][0] =	000.000;
        axis_magic_volume[39][1] =	000.000;
        axis_magic_volume[39][2] =	000.000;



        double sklad2MagicVolume = 40806.7;

        //magicVolume REBALANCE

        sklad2MagicVolume = 0.;

        for(int i = 0; i < 36; i++)
        {
            for(int k = 0; k < 3; k++)
            {
                sklad2MagicVolume += axis_magic_volume[i][k];
            }
        }

        //std::cout << "\nDEBUG FULL MAGIC VOLUME = " << sklad2MagicVolume << std::endl;

        for(int i = 0; i < 36; i++)
        {
            for(int k = 0; k < 3; k++)
            {
                axis_magic_volume[i][k] /= sklad2MagicVolume;
                axis_magic_volume[i][k] *= inputMagicVolume;
            }
        }


        std::ofstream axis_2_Volume("axis_2_Volume.txt");

        bool axisFlag;




        //unsigned long long pointCounter = 0;
        // double Axis2Volume[36][3];
        // bool Axis2VolumeFlag[36][3];
        double Axis2Volume[40][3];
        bool Axis2VolumeFlag[40][3];
        double lostVolume = 0.;
        // int Axis2VolumePointCounter[36][3];
        int Axis2VolumePointCounter[40][3];
        // for (int i = 0; i < 36; i++)
        for (int i = 0; i < 40; i++)
        {
            for (int k = 0; k < 3; k++)
            {
                Axis2Volume[i][k] = 0.;
                Axis2VolumePointCounter[i][k] = 0;
            }
        }

        size_t axisX;
        size_t axisY;
        double fullAxis2Volume = 0;


        for (size_t i = 0; i < xnumber; i++)
        {
            for (size_t j = 0; j < ynumber; j++)
            {

                if (i < (xnumber - 1)) // 4 сценария от положения области (в основной зоне, два краевых, один угловой)
                {
                    if (j < (ynumber - 1)) // основная зона
                    {
                        x = (i + 0.5) * gridStep;
                        y = (j + 0.5) * gridStep;
                    }
                    else { // краевая по оси y зона
                        x = (i + 0.5) * gridStep;
                        y = j * gridStep + (yLenth - j * gridStep) * 0.5;
                    }
                }
                else {
                    if (j < (ynumber - 1)) //краевая по оси x зона
                    {
                        x = i * gridStep + (xLenth - i * gridStep) * 0.5;
                        y = (j + 0.5) * gridStep;
                    }
                    else { //угловой случай (он такой один)
                        x = i * gridStep + (xLenth - i * gridStep) * 0.5;
                        y = j * gridStep + (yLenth - j * gridStep) * 0.5;
                    }
                }
                
                    
                get2Axis(x + lowX, y + lowY, axisX, axisY, axisFlag);
                
                if (axisFlag)
                {
                Axis2Volume[axisX][axisY] += ap[i][j].high * ap[i][j].area;
                Axis2VolumePointCounter[axisX][axisY] += 1;
                }
                else {
                    std::cout << "ERR LOST AREA in #2 [" << i << "][" << j << "]" << std::endl;
                }
            }
        }



        
        for (int i = 0; i < 36; i++)
        {
            for (int k = 0; k < 3; k++)
            {
                if (Axis2VolumePointCounter[i][k] != 0)
                {
                    Axis2Volume[i][k] -= axis_magic_volume[i][k];
                    if (Axis2Volume[i][k] < 0.)
                    {
                    Axis2VolumeFlag[i][k] = false;
                    lostVolume += -Axis2Volume[i][k];
                    Axis2Volume[i][k] = 0.;
                    }
                    else 
                    {
                        Axis2VolumeFlag[i][k] = true;
                    }
                    //fullAxis1Volume += Axis1Volume[i][k];
                    //cout << "volume[" << i +1<< "][" << k +1<< "] ="<< Axis1Volume[i][k] << endl;
                    //axis_1_Volume << "volume[" << i + 1 << "][" << k + 1 << "] =" << Axis1Volume[i][k] << "; total areas = " << Axis1VolumePointCounter[i][k] << "\n";
                }
                else {
                    std::cout << "volume[" << i + 77 << "][" << k + 1 << "] = ERROR" << std::endl;
                }
            }
        }



        double lostVolumeStep = 0;
        int goodAxisCounter = 0;
        while (lostVolume >= 0.01)
        {
            //std::cout << "\nDEBUG MSG, correctingVolume\n";
            goodAxisCounter = 0;
            for (int i = 0; i < 36; i++)
            {
                for (int k = 0; k < 3; k++)
                {
                    if (Axis2VolumeFlag[i][k] == true) goodAxisCounter++;
                }
            }
            lostVolumeStep = lostVolume / goodAxisCounter;
            lostVolume = 0.;
            for (int i = 0; i < 36; i++)
            {
                for (int k = 0; k < 3; k++)
                {
                    if (Axis2VolumeFlag[i][k] == true)
                    {
                        Axis2Volume[i][k] -= lostVolumeStep;
                        if (Axis2Volume[i][k] < 0.)
                        {
                            lostVolume += -Axis2Volume[i][k];
                            Axis2Volume[i][k] = 0.;
                            Axis2VolumeFlag[i][k] = false;
                        }
                    }
                }
            }
        }



        //std::ofstream sqlFile("forSQL222.tmp", std::ios_base::app);
        for (int i = 0; i < 36; i++)
        {
            for (int k = 0; k < 3; k++)
            {
                fullAxis2Volume += Axis2Volume[i][k];
                //std::cout << "volume[" << i + 1 << "][" << k + 1 << "] =" << Axis1Volume[i][k] << std::endl;
                axis_2_Volume << std::fixed << std::setprecision(2) << "northwarhouse\t" << i + 77 << "\t" << k + 1 << "\t" << Axis2Volume[i][k] << "\t2.82" <<"\t"<< Axis2Volume[i][k]*2.82 << "\n";
                //sqlFile << "northwarhouse\t" << i+77 <<"\t"<< k+1 <<"\t"<< Axis2Volume[i][k] <<"\t"<< "2.76" <<"\t"<< Axis2Volume[i][k]*2.76<< "\n";
            }
        }



        //axis_2_Volume << "FULL Axis2 Volume = " << fullAxis2Volume;
        axis_2_Volume.close();

        if (AxisFileName != "NULL")
        {
            std::ofstream axis2FileExel(AxisFileName);
            for (int i = 0; i < 36; i++)
            {
                axis2FileExel << "Axis#" <<i+77<<"\t";
            }
            axis2FileExel << "\n";

            for (int k = 0; k < 3; k++)
            {
                for (int i = 0; i < 36; i++)
                {
                    axis2FileExel << Axis2Volume[i][k] << "\t";
                }
                axis2FileExel << "\n";
            }
            axis2FileExel.close();
        }
    }


    for (int i = 0 ; i < xnumber; i++)
        delete[] ap[i];
    delete[] ap;
    
    std::cout << "\n" << cloudFilename << ", has " << zeroSpots << " sero spots" << std::endl;


    return volume;
}


void get1Axis(double x, double y, size_t& axis_x, size_t& axis_y , bool &flag)
{
    flag = true;
    double x1 = 0.53;
    double x2 = 215.848;
    //double y1 = -21.315; prev version
    double y1 = -21.6;
    //double y2 = 4.865;
    double y2 = 4.58;

    double z1 = -23.356;
    z1 = -23.23;

    if ((x >= x1) && (x <= (x1 + 5.6)))
        axis_x = 17;
    else{
        if ((x >= (x2 - 5.6)) && (x <= x2))
            axis_x = 52;
        else{
            if ((x >= x1) && (x <= x2))
                axis_x = trunc((x - x1 - 5.6) / 6.) + 18;
            else{
                std::cout << "ERR, X NOT IN RANGE, x = " << x << std::endl;
                flag = false;
            }
        }
    }

    if ((y >= y1) && (y <= y2))
    {
        axis_y = 3 - trunc((y - y1) / 8.75);
    }
    else
    {
        std::cout << "ERR, Y NOT IN RANGE, y = " << y << std::endl;
        flag = false;
    }



    axis_x -= 1;
    axis_y -= 1;
}

void get2Axis(double x, double y, size_t& axis_x, size_t& axis_y , bool &flag)
{
    flag = true;
    //TODO: (13.03.2025) MOVE THIS CONFIG PARAM THE FUCK OUT OF HERE
    // AND REFACTOR THE SHIT OUT OF THIS FUNCTION
    double x1 = 367.953;
    double y1 = -21.6;

    // double x2 = 581.147;
    // double x2 = x1 + 6.*40;




    // double y2 = 4.65; // y1 + 8.75 * 3

    // double z1 = -23.356;
    // z1 = -23.23;

    if ((x >= x1) && (x <= x1 + 40 * 6.)){
        axis_x = trunc((x - x1) / 6.);
    }else{
        std::cout << "ERR, X NOT IN RANGE, x = " << x << std::endl;
        flag = false;
    }
    if ((y >= y1) && (y <= y1+8.75*3)){
        axis_y = trunc((y - y1) / 8.75);
    }else{
        std::cout << "ERR, Y NOT IN RANGE, y = " << x << std::endl;
        flag = false;
    }

}

