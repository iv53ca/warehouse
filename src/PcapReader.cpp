/**
 * @file PcapReader.cpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief definition of PcapReader class methods
 * @version 0.1
 * @date 01-11-2022
 * 
 * @copyright Copyright (c) 2022 Luftera
 * 
 */

#include <sstream>
#include "PcapReader.hpp"

//#define ERRMSG std::cout << "\nERROR in file __FILE__, line __LINE__\n";

/**
 * @brief Destroy the Pcap Reader:: Pcap Reader object
 * 
 */
PcapReader::~PcapReader()
{
	file.close();
}

/**
 * @brief Construct a new PcapReader object
 * 
 * @param filename filename or full path to .pcap file
 */
PcapReader::PcapReader(const std::string& filename) : file{filename, std::ios::in | std::ios::binary}, filename(filename) {}

/**
 * @brief get next point data packet in a file
 * 
 * @return SingleReturnPointPacket struct to hold points from packet
 */
SingleReturnPointPacket PcapReader::getDataPacket()
{
    success = false;
	uint8_t ffCounter = 0;
	bool reading = true;
	uint8_t buff = file.get();
	while(reading && file.good())
	{
		for(int i = 0 ; i < 1248; i++)
			dataPacket[i] = 0;

		while ((ffCounter < 6) && (file.good()))
		{
			if(buff == 0xff)
				ffCounter++;
			else
				ffCounter = 0;
			buff = file.get();
		}
		for(int i = 0; i < 6; i++)
			dataPacket[i] = 0xff;

		for(int i = 6; (i < 44 && file.good()); i++)
		{
			dataPacket[i] = buff;
			buff = file.get();
		}

		if(dataPacket[42] == 0xff && dataPacket[43] == 0xee)
		{
			reading = false;
			for(int i = 44; (i < 1248 && file.good()); i++)
			{
				dataPacket[i] = buff;
				buff = file.get();
			}
		}
	}
	if (file.good()) success = true;

    SingleReturnPointPacket single_return_point_packet{};
    auto stringbuf = std::stringbuf();
    stringbuf.sputn(reinterpret_cast<char*>(dataPacket), 1248);
    std::istream data_stream(&stringbuf);
    data_stream >> std::noskipws >> single_return_point_packet;

	return single_return_point_packet;
}

/**
 * @brief write next navigation packet to positionPacket byte array
 * 
 * @return success if everything alright 
 */
bool PcapReader::getPositionPacket()
{

	uint8_t ffCounter = 0;
	bool reading = true;
	success = false;
	uint8_t buff = file.get();
	while(reading && (file.good()))
	{
		for(int i = 0 ; i < 554; i++)
		    positionPacket[i] = 0;
		while ((ffCounter < 6)&&file.good())
		{
			if(buff == 0xff)
				ffCounter++;
			else
				ffCounter = 0;
			buff = file.get();
		}
		for(int i = 0; i < 6; i++)
			positionPacket[i] = 0xff;
		for(int i = 6; ((i < 254)&&(file.good())); i++)
		{
			positionPacket[i] = buff;
			buff = file.get();
		}
		if((positionPacket[43] == 0x00)&&
		(positionPacket[248] == '$')&&
		(positionPacket[249] == 'G')&&
		(positionPacket[250] == 'P')&&
		(positionPacket[251] == 'R')&&
		(positionPacket[252] == 'M')&&
		(positionPacket[253] == 'C'))
		{
			reading = false;
			for(int i = 254; ((i < 554)&&(file.good())); i++)
			{
				positionPacket[i] = buff;
				buff = file.get();
			}
		}
	}
	if (file.good()) success = true;
	return success;
}
