/**
 * @file cloudCoordinateOperations.cpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief definition of methods for class of matrix transformations
 * @version 0.1
 * @date 03-11-2022
 * 
 * @copyright Copyright (c) 2022 Luftera
 * 
 */

#include "cloudCoordinateOperations.h"
#include <math.h>



void coordinateRotate(double& x, double& y, double& z, rotationUnit& rotate)
{
    rotate.finalMultiply(x, y, z);
}

void coordinateShift(double& x,
    double& y,
    double& z,

    double deltaX,
    double deltaY,
    double deltaZ
)
{
    x = x + deltaX;
    y = y + deltaY;
    z = z + deltaZ;
}

bool coordinateCut(double x,
    double y,
    double z,

    double lowX,
    double highX,

    double lowY,
    double highY,

    double lowZ,
    double highZ
)
{
    return (((x > lowX) && (x < highX)) && ((y > lowY) && (y < highY)) && ((z > lowZ) && (z < highZ)));
}





void rotationUnit::setPitchMatrix(double pitch)
{
    double pi = 3.14159265;
    pitch = pitch * pi / 180.;
    pitchMat[0][0] = cos(pitch);
    pitchMat[0][1] = 0;
    pitchMat[0][2] = sin(pitch);
    pitchMat[1][0] = 0;
    pitchMat[1][1] = 1;
    pitchMat[1][2] = 0;
    pitchMat[2][0] = -sin(pitch);
    pitchMat[2][1] = 0;
    pitchMat[2][2] = cos(pitch);
}

void rotationUnit::setRollMatrix(double roll)
{
    double pi = 3.14159265;
    roll = roll * pi / 180.;
    rollMat[0][0] = 1;
    rollMat[0][1] = 0;
    rollMat[0][2] = 0;
    rollMat[1][0] = 0;
    rollMat[1][1] = cos(roll);
    rollMat[1][2] = -sin(roll);
    rollMat[2][0] = 0;
    rollMat[2][1] = sin(roll);
    rollMat[2][2] = cos(roll);
}

void rotationUnit::setYawMatrix(double yaw)
{
    double pi = 3.14159265;
    yaw = yaw * pi / 180.;
    yawMat[0][0] = cos(yaw);
    yawMat[0][1] = -sin(yaw);
    yawMat[0][2] = 0;
    yawMat[1][0] = sin(yaw);
    yawMat[1][1] = cos(yaw);
    yawMat[1][2] = 0;
    yawMat[2][0] = 0;
    yawMat[2][1] = 0;
    yawMat[2][2] = 1;
}

void rotationUnit::multiply()
{
    //double pi = 3.14159265;
    double tmpMat[3][3];

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            tmpMat[i][j] = 0;
            for (int k = 0; k < 3; k++)
                tmpMat[i][j] += pitchMat[i][k] * yawMat[k][j];
        }
    }

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            multiplicationMat[i][j] = 0;
            for (int k = 0; k < 3; k++)
                multiplicationMat[i][j] += tmpMat[i][k] * rollMat[k][j];
        }
    }
}



void rotationUnit::finalMultiply(double& X, double& Y, double& Z)
{
    double tmpX, tmpY, tmpZ;
    tmpX = multiplicationMat[0][0] * X + multiplicationMat[0][1] * Y + multiplicationMat[0][2] * Z;
    tmpY = multiplicationMat[1][0] * X + multiplicationMat[1][1] * Y + multiplicationMat[1][2] * Z;
    tmpZ = multiplicationMat[2][0] * X + multiplicationMat[2][1] * Y + multiplicationMat[2][2] * Z;
    X = tmpX;
    Y = tmpY;
    Z = tmpZ;
}

rotationUnit::rotationUnit()
{

}

rotationUnit::rotationUnit(double roll, double yaw, double pitch)
{
    setPitchMatrix(pitch);
    setRollMatrix(roll);
    setYawMatrix(yaw);
    multiply();
}

rotationUnit::~rotationUnit()
{

}