/**
 * @file SingleReturnPointPacket.hpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief structure to store lidar point packet information in SRP mode
 * @version 0.1
 * @date 04-11-2022
 * 
 * @copyright Copyright (c) 2022 Luftera
 * 
 * structure to store lidar .pcap point packet information in SRPP (Single Return Point) mode
 */


#ifndef singleReturnPointPacketGUARD
#define singleReturnPointPacketGUARD

#include <cstdint> // uint8_t
#include <istream>

struct ChannelDataPoint {
    uint16_t distance; // 2 mm granularity, 0==fail
    uint8_t calibrated_reflectivity; // signal intensety from object

    friend std::istream& operator>>(std::istream& input, ChannelDataPoint& object);
    friend bool operator==(const ChannelDataPoint& a, const ChannelDataPoint& b);
};

struct FiringSequence {
    ChannelDataPoint channel_data_point[16];

    friend std::istream& operator>>(std::istream& input, FiringSequence& object);
    friend bool operator==(const FiringSequence& a, const FiringSequence& b);
};

struct DataBlock {
    uint16_t flag; // 0xffee
    uint16_t azimuth; //represents an angle in hundredths of a degree
    FiringSequence firing_sequence[2];

    friend std::istream& operator>>(std::istream& input, DataBlock& object);
    friend bool operator==(const DataBlock& a, const DataBlock& b);
};

struct SingleReturnPointPacket {
    uint8_t UDPHeader[42]; // udp + ip(?) header
    DataBlock data_block[12];
    uint32_t timeStamp; // marking the moment of the first data point in the first firing sequence of the first block; value is the number of microseconds elapsed since the top of the hour
    uint16_t factoryBytes; // lets you understand type of laser and type of data packet

    friend std::istream& operator>>(std::istream& input, SingleReturnPointPacket& object);
    friend bool operator==(const SingleReturnPointPacket& a, const SingleReturnPointPacket& b);
};

#endif // pointPacket
