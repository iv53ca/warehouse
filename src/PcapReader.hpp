/**
 * @file PcapReader.hpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief declaration of a PcapReader class for reading .pcap file
 * @version 0.1
 * @date 01-11-2022
 * 
 * @copyright Copyright (c) 2022 Luftera
 * @todo reWrite using buffer for ifstream (29.07.2021) ???
 */

#ifndef PCAPREADERGUARDGUARD
#define PCAPREADERGUARDGUARD

/*
 * TODO : reWrite using buffer for ifstream (29.07.2021)
 */


#include <fstream>
#include <vector>
#include <cstdint> //uint8_t
#include "SingleReturnPointPacket.hpp"

/**
 * @brief class for reading .pcap file
 * 
 * has two methods: for reading navigation packets
 * and reading packets of points information
 */
class PcapReader
{
public:
	std::ifstream file;
	std::string filename;
	uint8_t dataPacket[1248]; /**< data packet from lidar containig points, timings and reflectivity*/
	uint8_t positionPacket[554]; /**< data packet from lidar containing navigation information from gnss and temp*/
    bool success{false}; /**< bool flag signaling if packet was parsed correctly*/

    ~PcapReader();
	explicit PcapReader(const std::string& filepath); /**< has only one constructor with string filename as parametr */
	
	/**
	 * @brief Get the point data packet
	 * 
	 * @return SingleReturnPointPacket 
	 */
	SingleReturnPointPacket getDataPacket(); 
	
	/**
	 * @brief Get the Position Packet object
	 * 
	 * @return success flag
	 */
	bool getPositionPacket();
};

#endif 