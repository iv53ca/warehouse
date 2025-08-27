/**
 * @file matrixDeadline.hpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief file for making transponation matrix to change from coordination of lidar to global coorfination system
 * @version 0.1
 * @date 03-11-2022
 * 
 * @copyright Copyright (c) 2022 luftera
 * 
 *
 * It can be optimised, but then it will be less readble(very less readble) 
 * it is used in packetProcessor
 */

#ifndef MATRIXDEDLINEGUARD
#define MATRIXDEDLINEGUARD



#include <cmath>


/**
 * @brief Set the Roll Matrix
 * 
 * @param mat reference to 3 by 3 matrix for roll transponation
 * @param roll roll angle in [deg]
 */
void setRollMatrix(double mat[][3], double roll)
{
	double pi = 3.14159265;
    roll = roll * pi / 180.;
    mat[0][0] = cos(roll);
    mat[0][1] = 0;
    mat[0][2] = - sin(roll);
    mat[1][0] = 0;
    mat[1][1] = 1;
    mat[1][2] = 0;
    mat[2][0] = sin(roll);
    mat[2][1] = 0;
    mat[2][2] = cos(roll);
}

/**
 * @brief Set the Pitch Matrix 
 * 
 * @param mat reference to 3 by 3 matrix for pitch transponation
 * @param pitch pitch angle in [deg]
 */
void setPitchMatrix(double mat[][3], double pitch)
{
	double pi = 3.14159265;
    pitch = pitch * pi / 180.;
    mat[0][0] = 1;
    mat[0][1] = 0;
    mat[0][2] = 0;
    mat[1][0] = 0;
    mat[1][1] = cos(pitch);
    mat[1][2] = sin(pitch);
    mat[2][0] = 0;
    mat[2][1] = - sin(pitch);
    mat[2][2] = cos(pitch);
}

/**
 * @brief Set the Yaw Matrix 
 * 
 * @param mat reference to 3 by 3 matrix for yaw transponation
 * @param yaw yaw angle in [deg]
 */
void setYawMatrix(double mat[][3], double yaw)
{
	double pi = 3.14159265;
    yaw = yaw * pi / 180.;
    mat[0][0] = cos(yaw);
    mat[0][1] = -sin(yaw);
    mat[0][2] = 0;
    mat[1][0] = sin(yaw);
    mat[1][1] = cos(yaw);
    mat[1][2] = 0;
    mat[2][0] = 0;
    mat[2][1] = 0;
    mat[2][2] = 1;
}


/**
 * @brief matrix multiplication of 2 3-by-3 matrices
 * 
 * @param m1 reference to first 3 by 3 matrix as input
 * @param m2 reference to seconf 3 by 3 matrix as input
 * @param m3 reference to 3 by 3 matrix as output (m3 = m1 * m2)
 */
void multiply(double m1[][3], double m2[][3], double m3[][3])
{
	double pi = 3.14159265;
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            m3[i][j] = 0;
            for(int k = 0; k < 3; k++)
                m3[i][j] += m1[i][k] * m2[k][j];
        }
    }
}

/**
 * @brief matrix transpose function for 3 by 3 matrix
 * 
 * @param m1 reference to 3 by 3 matrix as input
 * @param m2 reference to 3 by 3 matrix as output
 */
void transpose(double m1[][3], double m2[][3])
{
	double pi = 3.14159265;
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            m2[i][j] = m1[j][i];
        }
    }
}

/**
 * @brief matrix multiplication of 3 by 3 matrix and 3 by 1 vector (not shure in order tbh)
 * 
 * @param mat reference to 3 by 3 transponation matrix
 * @param locX local x coordinat (LIDAR)
 * @param locY local y coordinat (LIDAR)
 * @param locZ local z coordinat (LIDAR)
 * @param globX global x coordinat (with LIDAR as (0, 0, 0))
 * @param globY global y coordinat (with LIDAR as (0, 0, 0))
 * @param globZ global z coordinat (with LIDAR as (0, 0, 0))
 */
void finalMultiply(double mat[][3], double locX, double locY, double locZ, double &globX, double &globY, double &globZ)
{
	double pi = 3.14159265;
    globX = mat[0][0] * locX + mat[0][1] * locY + mat[0][2] * locZ;
    globY = mat[1][0] * locX + mat[1][1] * locY + mat[1][2] * locZ;
    globZ = mat[2][0] * locX + mat[2][1] * locY + mat[2][2] * locZ;
}












#endif // MATRIXDEDLINEGUARD
