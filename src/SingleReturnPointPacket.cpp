/**
 * @file SingleReturnPointPacket.cpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief definition of functions for structure to store lidar point packet information in SRP mode
 * @version 0.1
 * @date 04-11-2022
 * 
 * @copyright Copyright (c) 2022 Luftera
 * 
 */

#include "SingleReturnPointPacket.hpp"
#include <cstddef>
#include <iostream>

/*
 * (int is from right to left)
 * 42 bytes of header(from left to right)
 * 12 datablocks of
 * 		0xffee flag (2 bytes)(from left to right)
 * 		azimuth (2 bytes)
 * 		2 firing sequenses of
 * 			16 datapoints of
 * 				distance (2 bytes)
 * 				reflcetivity (1 byte)
 * timestamp (4 bytes)
 * factory bytes (2 bytes)
 * 								[1248 bytes total]
 */


std::istream& operator>>(std::istream& input, ChannelDataPoint &object) {
    uint8_t reading_buffer;

    for (size_t i = 0; i < 2; ++i) {
        input >> reading_buffer;
        object.distance |= reading_buffer << (8 * i);
    }
    input >> object.calibrated_reflectivity;

    return input;
}

std::istream& operator>>(std::istream& input, FiringSequence &object) {
    for (auto& value : object.channel_data_point) {
        input >> value;
    }
    return input;
}

std::istream& operator>>(std::istream& input, DataBlock &object) {
    uint8_t reading_buffer;
    for (size_t i = 0; i < 2; ++i) {
        input >> reading_buffer;
        object.flag |= reading_buffer << (8 * (1 - i));
    }
    for (size_t i = 0; i < 2; ++i) {
        input >> reading_buffer;
        object.azimuth |= reading_buffer << (8 * i);
    }
    for (auto& value : object.firing_sequence) {
        input >> value;
    }
    return input;
}

std::istream& operator>>(std::istream& input, SingleReturnPointPacket &object) {
    uint8_t reading_buffer;
    for (auto& value : object.UDPHeader) {
        input >> value;
	}
	for (auto & value : object.data_block) {
		input >> value;
	}
	for (size_t i = 0; i < 4; ++i) {
        input >> reading_buffer;
		object.timeStamp |= reading_buffer << (8 * i);
	}
    for (size_t i = 0; i < 2; ++i) {
        input >> reading_buffer;
        object.factoryBytes |= reading_buffer << (8 * i);
    }
    return input;
}

// Debug related part
bool operator==(const ChannelDataPoint &a, const ChannelDataPoint &b) {
    if (a.distance != b.distance) {
        std::cout << "distance" << std::endl;
        return false;
    }
    if (a.calibrated_reflectivity != b.calibrated_reflectivity) {
        std::cout << "calibrated_reflectivity" << std::endl;
        return false;
    }
    return true;
}

bool operator==(const FiringSequence &a, const FiringSequence &b) {
    for (size_t i = 0; i < 16; ++i) {
        if (!(a.channel_data_point[i] == b.channel_data_point[i])) {
            std::cout << "channel_data_point[" << i << "]" << std::endl;
            return false;
        }
    }
    return true;
}

bool operator==(const DataBlock &a, const DataBlock &b) {
    for (size_t i = 0; i < 2; ++i) {
        if (!(a.firing_sequence[i] == b.firing_sequence[i])) {
            std::cout << "firing_sequence[" << i << "]" << std::endl;
            return false;
        }
    }
    return a.azimuth == b.azimuth && a.flag == b.flag;
}

bool operator==(const SingleReturnPointPacket &a, const SingleReturnPointPacket &b) {
    for (size_t i = 0; i < 12; ++i) {
        if (!(a.data_block[i] == b.data_block[i])) {
            std::cout << "data_block[" << i << "]" << std::endl;
            return false;
        }
    }
    for (size_t i = 0; i < 42; ++i) {
        if (a.UDPHeader[i] != b.UDPHeader[i]) {
            std::cout << "UDPHeader[" << i << "]" << std::endl;
            return false;
        }
    }
    return a.factoryBytes == b.factoryBytes && a.timeStamp == b.timeStamp;
}
