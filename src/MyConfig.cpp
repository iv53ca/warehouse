/**
 * @file MyConfig.cpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief [need changes] file for class to read and store configuration information methods definition
 * @version 0.1
 * @date 03-11-2022
 * 
 * @copyright Copyright (c) 2022 luftera
 * 
 * @todo it realy needs changes, its writen awful[03-11-2022]
 */

#include "MyConfig.hpp"
#include <iostream>

//#include <libconfig.h++>

using namespace std;
//using namespace libconfig;

// MyConfig::~MyConfig()
// {
// 	file.close();
// }

// MyConfig::MyConfig(const std::string& filename) : file(filename), filename(filename) {
//     readFile();
//     file.close();
// }

// void MyConfig::readFile()
// {

// //	libconfig::Config cfg;
// /*
// 	cfg.readFile(filename);
// 	conf.pcapFilename = (string)cfg.lookup("pcap");
// 	conf.logFilename = (string)cfg.lookup("log");
// 	conf.pcapParams.azimutLow = cfg.lookup("azimutLow");
// 	conf.pcapParams.azimutHigh = cfg.lookup("azimutHigh");
// 	conf.pcapParams.roll = cfg.lookup("roll");
// 	conf.pcapParams.pitch = cfg.lookup("pitch");
// 	conf.pcapParams.heading = cfg.lookup("heading");
// 	conf.pcapParams.magicWheel = cfg.lookup("magicWheel"); 
// 	conf.warehouseParams.xLow = cfg.lookup("xLow");
// 	conf.warehouseParams.xHigh = cfg.lookup("xHigh");
// 	conf.warehouseParams.yLow = cfg.lookup("yLow");
// 	conf.warehouseParams.yHigh = cfg.lookup("yHigh");
// 	conf.warehouseParams.zLow = cfg.lookup("zLow");
// 	conf.warehouseParams.zHigh = cfg.lookup("zHigh");
// 	conf.warehouseParams.xOfset = cfg.lookup("xOfset");
// 	conf.warehouseParams.yOfset = cfg.lookup("yOfset");
// 	conf.warehouseParams.zOfset = cfg.lookup("zOfset");
// 	conf.gridStep = cfg.lookup("gridStep");
// 	conf.stack.numberOfPiles = cfg.lookup("numberOfPiles");
// */

// 	//________
// 	std::string line;
// 	std::string word;
// 	std::stringstream sstream;
// 	int lineCounter = 0;
	
// 	while(getline(file, line))
// 	{
// 		lineCounter++;
// 		sstream << line;
		
// 		switch(lineCounter)
// 		{
// 			case 1:
// 				sstream >> conf.pcapFilename;
// //				std::cout << conf.pcapFilename;
// 			break;
// 			case 2:
// 				sstream >> conf.logFilename;
// 			break;
// 			case 3:
// 				sstream >> word >> word >> conf.pcapParams.azimutLow;
// 			break;
// 			case 4:
// 				sstream >> word >> word >> conf.pcapParams.azimutHigh;
// 			break;
// 			case 5:
// 				sstream >> word >> word >> conf.pcapParams.roll;
// 			break;
// 			case 6:
// 				sstream >> word >> word >> conf.pcapParams.pitch;
// 			break;
// 			case 7:
// 				sstream >> word >> word >> conf.pcapParams.heading;
// 			break;
// 			case 8:
// 				sstream >> word >> word >> conf.pcapParams.magicWheel;
// 			break;
// 			case 9:
// 			break;
// 			case 10:
// 				sstream >> word >> word >> conf.warehouseParams.xLow;
// 			break;
// 			case 11:
// 				sstream >> word >> word >> conf.warehouseParams.xHigh;
// 			break;
// 			case 12:
// 				sstream >> word >> word >> conf.warehouseParams.yLow;
// 			break;
// 			case 13:
// 				sstream >> word >> word >> conf.warehouseParams.yHigh;
// 			break;
// 			case 14:
// 				sstream >> word >> word >> conf.warehouseParams.zLow;
// 			break;
// 			case 15:
// 				sstream >> word >> word >> conf.warehouseParams.zHigh;
// 			break;
// 			case 16:
// 				sstream >> word >> word >> conf.warehouseParams.xOfset;
// 			break;
// 			case 17:
// 				sstream >> word >> word >> conf.warehouseParams.yOfset;
// 			break;
// 			case 18:
// 				sstream >> word >> word >> conf.warehouseParams.zOfset;
// 			break;
// 			case 19:
// 			break;
// 			case 20:
// 			break;
// 			case 21:
// 				sstream >> word >> word >> conf.gridStep;
// 			break;
// 			case 22:
// 			break;
// 			case 23:
// 			break;
// 			case 24:
// 				sstream >> word >> word >> conf.stack.numberOfPiles;
// 			break;
// 			default:
// 			break;
// 		}
		
// 		if(lineCounter > 24)
// 		{
// 			if((lineCounter - 25) % 3 == 1)
// 				sstream >> word >> word >> conf.stack.pile[(lineCounter - 25) / 3].xLow;
// 			if((lineCounter - 25) % 3 == 2)
// 				sstream >> word >> word >> conf.stack.pile[(lineCounter - 25) / 3].xHigh;
// 		}
		
// 		std::stringstream().swap(sstream);
// 	}
	
	
// }

// void MyConfig::show()
// {
// 	std::cout << "\n\tCONFIGURATION :\n";
// 	std::cout << "\n\t\t.pcap params :";
// 	std::cout << "\nazimuth low : ";
// 	std::cout << conf.pcapParams.azimutLow;
// 	std::cout << "\nazimuth high : ";
// 	std::cout << conf.pcapParams.azimutHigh;
// 	std::cout << "\nroll : ";
// 	std::cout << conf.pcapParams.roll;
// 	std::cout << "\npitch : ";
// 	std::cout << conf.pcapParams.pitch;
// 	std::cout << "\nheading : ";
// 	std::cout << conf.pcapParams.heading;
// 	std::cout << "\nmagicWheel : ";
// 	std::cout << conf.pcapParams.magicWheel;
// 	std::cout << "\n\t\twarehouse params :";
// 	std::cout << "\nxlow : ";
// 	std::cout << conf.warehouseParams.xLow;
// 	std::cout << "\nxhigh : ";
// 	std::cout << conf.warehouseParams.xHigh;
// 	std::cout << "\nylow : ";
// 	std::cout << conf.warehouseParams.yLow;
// 	std::cout << "\nyhigh : ";
// 	std::cout << conf.warehouseParams.yHigh;
// 	std::cout << "\nzlow : ";
// 	std::cout << conf.warehouseParams.zLow;
// 	std::cout << "\nzhigh : ";
// 	std::cout << conf.warehouseParams.zHigh;
// 	std::cout << "\nxofset : ";
// 	std::cout << conf.warehouseParams.xOfset;
// 	std::cout << "\nyofset : ";
// 	std::cout << conf.warehouseParams.yOfset;
// 	std::cout << "\nzofset : ";
// 	std::cout << conf.warehouseParams.zOfset;
// 	std::cout << "\n\t\tvolume params :";
// 	std::cout << "\nvolume grid step :";
// 	std::cout << conf.gridStep;
// 	std::cout << "\n\t\theaps params :";
// 	std::cout << "\nnumber of heaps :";
// 	std::cout << conf.stack.numberOfPiles;
// 	for(int i = 0; i < conf.stack.numberOfPiles; i++)
// 	{
// 		std::cout << "\nheap #" << i+1;
// 		std::cout << "\nxlow : " << conf.stack.pile[i].xLow;
// 		std::cout << "\nxhigh : " << conf.stack.pile[i].xHigh;
// 	}
// }
