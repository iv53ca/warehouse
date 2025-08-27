/**
 * @file PacketProcessor.hpp
 * @author rebenkoy (rebenkoy@example.com)
 * @brief class for getting vector of [ReflectivityAnnotatedCoordinates] 
            out of [SingleReturnPointPacket] of lidar data
 * @date 08-21-2021
 * 
 */
//
// Created by rebenkoy on 8/21/21.
//

#ifndef PACKETPROCESSOR
#define PACKETPROCESSOR

#define PI 3.14159265

#include <vector>

#include "SingleReturnPointPacket.hpp"
#include "OdometrReader.hpp"
#include "MyConfig.hpp"

/**
 * @brief structure to hold information about global coordinate (x, y, z) and reflectivity(1 byte)
 * 
 */
struct ReflectivityAnnotatedCoordinates {
    double UTMX, UTMY, UTMZ;
    uint8_t reflectivity;
};

/**
 * @brief class for getting global points out of pcap point packet
 * 
 */
class PacketProcessor {
private:
    /**
     * @brief vertical angles of LIDAR laser emitters
     * 
     * vertical angles of LIDAR laser emitters by index in [deg]
     * see page 54 of vlp16 datasheet for additional information
     */
    int vAngle[16] = {-15, 1, -13, 3, -11, 5, -9, 7, -7, 9, -5, 11, -3, 13, -1, 15};

    // see page 64 of vlp16 datasheet for additional information
    double Time_PerShot = 0.000002304;
    double Time_Per16Shot = 0.000055296;

    double UTMX = 0, UTMY = 0, UTMZ = 0; // UTM - Universal Transverse Mercator

//    long long currentHour = 0;
//    int secPerHour = 3600;
//    uint32_t PREVtimestamp = 0;

    OdometerReader& odometer_reader; // to get distance out of navigation file
    const MyConfig& config; // configuration parameters

public:
    PacketProcessor(OdometerReader& odometer_reader, const MyConfig& config): odometer_reader(odometer_reader), config(config) {}; //construct with references to config and navigation filename

    /**
     * @brief method to get vector of global coordinates with reflectivity out of LIDAR point packet
     * 
     * @param packet reference to [SingleReturnPointPacket] LIDAR point packet 
     * @return std::vector<ReflectivityAnnotatedCoordinates> vector of global coordinates with reflectivity
     */
    std::vector<ReflectivityAnnotatedCoordinates> process_packet(const SingleReturnPointPacket& packet);
};


#endif //PACKETPROCESSOR
