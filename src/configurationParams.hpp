/**
 * @file configurationParams.hpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief [need changes] file for struct to store configuration parameters used in myConfig class (myConfig.hpp)
 * @version 0.1
 * @date 03-11-2022
 * 
 * @copyright Copyright (c) 2022 Luftera
 * 
 * currently some functions/classes uses this struct and some dont (use their own config files)
 * the way this struct is writen - its almost imposible to change or add configuration parametrs 
 * so it needs to be changed
 * @todo change the way configuration parameters writen and currently used [03-11-2022]
 */

#ifndef CONFIGPARAMSGUARD
#define CONFIGPARAMSGUARD

#include <cstdlib>
#include <string>

/**
 * @brief [need changes] struct to store configuration parameters
 * 
 * was written before we started using more than one LIDAR, so it specifies only one .pcap file
 * and all parameters are specified for one lidar, so warehouse with two LIDARs need two such files
 * plus many more config files which were added later (because its almast imposible to add parameters to this)
 */
struct configParams
{
	std::string pcapFilename;
	std::string logFilename;
	struct 
	{
		double azimutLow = 0;
		double azimutHigh = 360;
		double roll = 0;
		double pitch = 0;
		double heading = 0;
		double magicWheel = 1;
	}pcapParams;
	struct 
	{
		double xLow = -1000;
		double xHigh = 1000;
		double yLow = -1000;
		double yHigh = 1000;
		double zLow = -1000;
		double zHigh = 1000;
		double xOfset = 0;
		double yOfset = 0;
		double zOfset = 0;
	}warehouseParams;
	struct 
	{
		size_t numberOfPiles = 0;
		struct  
		{
			double xLow  = 0;
			double xHigh = 0;
		}pile[100];
	}stack;
	double gridStep = 0.;

};





#endif // CONFIGPARAMSGUARD
