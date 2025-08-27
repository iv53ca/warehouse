/**
 * @file cloudVolume.hpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief file for calculation of point cloud volume
 * @version 0.1
 * @date 03-11-2022
 * 
 * @copyright Copyright (c) 2022 Luftera
 * @todo make it better ?
 */

#ifndef CLOUDVOLUMEGUARD
#define CLOUDVOLUMEGUARD

#include <string>

struct areaPoint
{
	double high = 0;
	int points = 0;
	double area = 0;
};

/**
 * @brief calculate point cloud volume
 * 
 * @param cloudFilename filename or full path to point cloud .txt
 * @param gridStep volume calculation of irregular cloud made through square grid 
 * @param lowX lowest x coordinate of cloud
 * @param lowY lowest y coordinate of cloud
 * @param lowZ lowest z coordinate of cloud, also used as ground level
 * @param highX highest x coordinate of cloud
 * @param highY highest y coordinate of cloud
 * @param highZ highest z coordinate of cloud
 * @param linearInterpFlag flag to use or not use linear interpolation for grid volume calculation
 * @param debugFileName [debug] if cpecified will create a point cloud representing values of grid
 * @param first_sklad_flag [temporary] flag to show if currently calculating volume of first depository on indoors warehouse
 * @param Axis1FileName [temporary][debug] if specified will create a list of axis volumes
 * @return double cloud volume in [m^3]
 */
double getCloudVolume(
                        std::string cloudFilename,
                        double gridStep,
                        double lowX,
                        double lowY,
                        double lowZ,
                        double highX,
                        double highY,
                        double highZ,
                        bool linearInterpFlag = true,
                        std::string debugFileName = "NULL",
                        int skladIndex = 0,
                        std::string Axis1FileName = "NULL",
						double inputMagicVolume = 0. // последнее проклятое решение

                    );

/**
 * @brief Get the Axis number from (x, y) coordinate
 * 
 * @param x x coordinate of point [m]
 * @param y y coordinate of point [m]
 * @param axis_x x number of axis
 * @param axis_y y nimber of axis
 * @param flag bool to show if point is inside axis zone
 */
void get1Axis(double x, double y, size_t& axis_x, size_t& axis_y, bool& flag);
void get2Axis(double x, double y, size_t& axis_x, size_t& axis_y, bool& flag);


#endif //CLOUDVOLUMEGUARD