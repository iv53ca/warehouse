/**
 * @file MyConfig.hpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief [need changes] file for class to read and store configuration information
 * @version 0.1
 * @date 03-11-2022
 * 
 * @copyright Copyright (c) 2022 Luftera
 * 
 */

#ifndef MYCONFIGCLASSGUARD
#define MYCONFIGCLASSGUARD

#include <fstream>
#include <string>
#include <sstream>

#include "configurationParams.hpp"



/**
 * @brief [need changes] class to read configuration information
 * 
 * [need changes]
 * was written before we started using more than one LIDAR, so it specifies only one .pcap file
 * and all parameters are specified for one lidar, so warehouse with two LIDARs need two such files
 * plus many more config files which were added later (because its almast imposible to add parameters to this)
 */
class MyConfig
{
public:
	configParams conf; /**< struct to store parameters */
};

#endif // MYCONFIGCLASSGUARD
