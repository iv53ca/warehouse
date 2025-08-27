/**
 * @file PacketProcessor.cpp
 * @author rebenkoy (rebenkoy@example.com)
 * @brief definition of methods for class for getting vector of [ReflectivityAnnotatedCoordinates] 
            out of [SingleReturnPointPacket] of lidar dat 
 * @version 0.1
 * @date 08-21-2021
 * 
 * 
 */

#include <cmath>

#include "PacketProcessor.hpp"
#include "matrixDeadline.hpp"

std::vector<ReflectivityAnnotatedCoordinates> PacketProcessor::process_packet(const SingleReturnPointPacket& packet) {

    double magicKoef = config.conf.pcapParams.magicWheel; //base volume of empty warehouse relative to base level

    double alpha, omega, radius, k; //alpha ,omega, k - angles
    double LidX, LidY, LidZ; //lid - in LIDAR coordinates
    double PointTime; // time of exectly current point
    double LocX, LocY, LocZ; // loc - in local coordinates (coordinate system of vehicle)
    double azimutDelta; // interpolated azimuth for pointTime

    //matrices of transponation through euler angles
    double matrixRoll[3][3];
    double matrixPitch[3][3];
    double matrixYaw[3][3];

    //matrices for multiplication output and transpose
    double matrixMultiply[3][3];
    double matrixMultiplySecond[3][3];
    double matrixTranspose[3][3];

    /**
     * @brief vector to store all output points
     * 
     */
    std::vector<ReflectivityAnnotatedCoordinates> output;

    for (int i = 0; i < 11; i++) // i is datablock index
    {
        for (int j = 0; j < 16; j++) // j is the lazer emitter index, AND by mistake we dont use half of datablock!!!
        {
            //filtering only interesting/central/nice emitters out of 16
            if ((j == 1)/* || (j == 3) || (j == 14) || (j == 12)*/) // getting to central rays (numbers 1 and 14)
            {
                if (packet.data_block[i].firing_sequence[j / 16].channel_data_point[j % 16].distance != 0) // add azimuth test here, if LIDAR didn't get reflection or got it too fast - distance is set to 0
                {
                    if (i != 11)//deleted 12-th datablock (long story, we cannot lineary interpolate azimuth angle for 12-th datablock, so we dont use it)
                    {
                        azimutDelta = packet.data_block[i + 1].azimuth * 0.01 +
                            ((packet.data_block[i].azimuth > packet.data_block[i + 1].azimuth) * 360.) -
                            packet.data_block[i].azimuth * 0.01;

                        if (azimutDelta > 360.) azimutDelta -= 360.;
                        azimutDelta = azimutDelta / (Time_Per16Shot * 2.);
                    }
                    //wtf, why do we use 12-th datablock ??
                    alpha = packet.data_block[i].azimuth * 0.01 + azimutDelta * (Time_Per16Shot * ((int)j / 16) +
                        (double)Time_PerShot * (j % 16)); // maybe shoud "...(double)Time_PerShot*((j-1)%16))"


                    if (alpha >= 360.) alpha -= 360.; 



                    omega = vAngle[j % 16];

                    //VERTICAL CORRECTION!!!!!!!
                    radius = packet.data_block[i].firing_sequence[j / 16].channel_data_point[j % 16].distance * 0.002;


                    //LidX = radius * cos(omega*PI/180.)*sin(alpha*PI/180.);
                    LidX = -radius * cos(omega * PI / 180.) * sin(alpha * PI / 180.);
                    LidY = radius * cos(omega * PI / 180.) * cos(alpha * PI / 180.);
                    LidZ = radius * sin(omega * PI / 180.);

                    PointTime = (double)packet.timeStamp * 1e-6 +
                        Time_Per16Shot * (2. * i + (double)((int)j / 16)) + (double)Time_PerShot * (j % 16);

                    /*
                    LocX =  LidX;
                    LocY =  LidZ;
                    LocZ =  LidY;
                    */


                    LocX = LidX;
                    LocY = LidZ;
                    LocZ = -LidY;




                    while ((odometer_reader.true_seconds < PointTime)&&(!odometer_reader.end)) //����������
                    {
                        if (odometer_reader.end) {
                            std::cerr << "[PacketProcessor] Odometer reached end of file before point time " << PointTime << std::endl;
                        }
                        odometer_reader.readLine();
                    }
                    alpha = config.conf.pcapParams.roll;
                    omega = config.conf.pcapParams.pitch;
                    k = config.conf.pcapParams.heading;

                    setRollMatrix(matrixRoll, omega);
                    setPitchMatrix(matrixPitch, alpha);
                    setYawMatrix(matrixYaw, k);
                    multiply(matrixRoll, matrixPitch, matrixMultiply);
                    multiply(matrixMultiply, matrixYaw, matrixMultiplySecond);
                    transpose(matrixMultiplySecond, matrixTranspose);
                    finalMultiply(matrixTranspose, LocX, LocY, LocZ, UTMX, UTMY, UTMZ);

                    UTMX += -odometer_reader.dist * magicKoef - odometer_reader.ofset; //FUCK we need to declare + or - !!!!!!!
                                                                    //magic koef ?? need testing

                    UTMY += 0;

                    UTMZ += 0;
                    uint8_t reflexivity = packet.data_block[i].firing_sequence[j / 16].channel_data_point[j % 16].calibrated_reflectivity;
                    output.push_back({ UTMX, UTMY, UTMZ, reflexivity });
                }
            }
        }
    }

    return output;
}