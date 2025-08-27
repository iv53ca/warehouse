/**
 * @file nmeaTrajReader.cpp
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief file for definition of mthods for calss to read file with navigation information that is done in nmea GPGGA (prev. GPRMC) style
 * @version 0.1
 * @date 03-11-2022
 * 
 * @copyright Copyright (c) 2022 Luftera
 * 
 * this was builded from odometr reader, so it has some unused parts
 */

/*
	std::ifstream nmeaFile;
	std::string filename;

	std::string timestamp;
	double dist{};
	double ofset;
	int lineNumber{};
	bool end = false;
	//_______
	int day{};
	int month{};
	int year{};
	int hour{};
	int minut{};
	double second{};
	//_______
	double true_seconds{};
	//_______

	explicit nmeaTrajReader(const std::string& filename, double odofset = 0.);
	bool readLine();
	void close();
	~nmeaTrajReader();
*/


/*
				   |________|,|_|,|________|, ,|___________|, ,          ,|_____|
[ 20:45:17 ] GPGGA,154517.00,5113.5724,N,05822.2722,E,4,45,0.7,248.89,M,-14.70,M,01,0000*47
			 GPGGA,hhmmss.ss,



*/


#include "nmeaTrajReader.h"
#include<math.h>

#include <iomanip>  


nmeaTrajReader::~nmeaTrajReader()
{
	nmeaFile.close();
}

void nmeaTrajReader::close()
{
	nmeaFile.close();
}

void nmeaTrajReader::setBase(double x, double y, double z)
{
	baseX = x;
	baseY = y;
	baseZ = z;
}

nmeaTrajReader::nmeaTrajReader(const std::string& filename, double odofset) : nmeaFile(filename), filename(filename) { ofset = odofset; }

bool nmeaTrajReader::readLine()
{
	std::string line;
	std::string trashword;
	std::stringstream sstream;
	std::string converter;
	std::string converterconverter; //dont ask

	char LatitudeHemisphere = 'N';
	double LatitudeMinuts = 0.;
	char LongitudeHemisphere = 'E';
	double LongitudeMinuts = 0.;

	if (getline(nmeaFile, line))
	{
		std::cout << std::setprecision(8);
		sstream << line;
		sstream >> trashword >> timestamp >> trashword >> nmeaMsg;
		//_____
		std::stringstream().swap(sstream);

		//true_seconds = second + minut * 60 + hour * 3600;

		//std::cout << "Debug timestamp : " << timestamp << std::endl << "Debug nmeaMsg : " << nmeaMsg << std::endl;

		//GPRMC, 125946.00, A, 5113.5960787, N, 05822.2893529, E, 0.055, 178.2, 270222, 0.0, E, A * 34

		//TODO : it can be done better, i just dont have paitience to do it
		converter = "";
		int nmeaCharCounter = 0;
		for (int i = nmeaCharCounter; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//GPRMC
		//std::cout << "converter1 : " << converter << std::endl;
		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter2 : " << converter << std::endl;
		if (converter.length() >= 6)
		{
			converterconverter = "";
			converterconverter += converter[0];
			converterconverter += converter[1];
			hour = stoi(converterconverter);
			//	std::cout << "\thour : " << hour << std::endl;

			converterconverter = "";
			converterconverter += converter[2];
			converterconverter += converter[3];
			minut = stoi(converterconverter);
			//std::cout << "\tminut : " << minut << std::endl;

			converterconverter = "";
			for (int i = 4; i < converter.length(); i++)
			{
				converterconverter += converter[i];
			}
			second = stod(converterconverter);
			//std::cout << "\tsecond : " << second << std::endl;
		}
		else
		{
			stringErr = true;
			hour = 0;
			minut = 0;
			second = 0.;
		}

		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter3 : " << converter << std::endl;
		if (!stringErr)
		{

			converterconverter = "";
			converterconverter += converter[0];
			converterconverter += converter[1];
			latitude = stod(converterconverter);

			converterconverter = "";
			for (int i = 2; i < converter.length(); i++) converterconverter += converter[i];
			LatitudeMinuts = stod(converterconverter);
			latitude += LatitudeMinuts / 60.;


		}
		//std::cout << "latitude : " << latitude << std::endl;




		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter4 : " << converter << std::endl;
		if (converter.length() > 0) LatitudeHemisphere = converter[0]; else stringErr = true;
		//std::cout << "LatitudeHemispher : " << LatitudeHemisphere << std::endl;




		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter5 : " << converter << std::endl;
		if (!stringErr)
		{

			converterconverter = "";
			converterconverter += converter[0];
			converterconverter += converter[1];
			converterconverter += converter[2];

			longitude = stod(converterconverter);

			converterconverter = "";
			for (int i = 3; i < converter.length(); i++) converterconverter += converter[i];
			LongitudeMinuts = stod(converterconverter);
			longitude += LongitudeMinuts / 60.;


		}
		//std::cout << "longitude : " << longitude << std::endl;



		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter6 : " << converter << std::endl;
		if (!stringErr)LongitudeHemisphere = converter[0];
		//std::cout << "LongitudeHemisphere : " << LongitudeHemisphere << std::endl;




		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter7 : " << converter << std::endl;
		if (!stringErr)fixType = converter[0];
		//std::cout << "fixType : " << fixType << std::endl;


		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter8 : " << converter << std::endl;
		if (!stringErr)NumberOfSatellites = stoi(converter);
		//std::cout << "NumberOfSatellites : " << NumberOfSatellites << std::endl;



		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter9 : " << converter << std::endl;
		if (!stringErr)HDOP = stod(converter);
		//std::cout << "HDOP : " << HDOP << std::endl;




		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter10 : " << converter << std::endl;
		if (!stringErr)ellOnSea = stod(converter);
		//std::cout << "ellOnSea : " << ellOnSea << std::endl;


		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter11 : " << converter << std::endl;
		//M


		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter12 : " << converter << std::endl;
		if (!stringErr)hEll = stod(converter);
		//std::cout << "hEll: " << hEll << std::endl;


		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter13 : " << converter << std::endl;
		//M



		converter = "";
		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter14 : " << converter << std::endl;
		converter = "";
		//age of RTK


		for (int i = nmeaCharCounter + 1; i < nmeaMsg.length(); i++)
		{
			nmeaCharCounter = i;
			if (nmeaMsg[i] == ',') break;
			converter += nmeaMsg[i];
		}
		//std::cout << "converter15 : " << converter << std::endl;
		//Correction station ID number

		//______________________________________________
		//std::cout << latitude << " " << longitude << " " << ellOnSea << std::endl;
		//constants
		double a = 6378137.00000;
		double b = 6356752.31420;
		double e2 = 0.00669438;
		double badPi = 3.141592654;

		//dekart goes here
		double N = a / sqrt(1 - e2 * sin(latitude * badPi / 180.) * sin(latitude * badPi / 180.));
		//std::cout <<std::setprecision(16) << "N : " << N << std::endl;

		double X = (N + ellOnSea) * cos(latitude * badPi / 180.) * cos(longitude * badPi / 180.);
		double Y = (N + ellOnSea) * cos(latitude * badPi / 180.) * sin(longitude * badPi / 180.);
		double Z = ((b * b) / (a * a) * N + ellOnSea) * sin(latitude * badPi / 180.);
		//std::cout << "X : " << X << std::endl;
		//std::cout << "Y : " << Y << std::endl;
		//std::cout << "Z : " << Z << std::endl;

		dist = sqrt((X - baseX) * (X - baseX) + (Y - baseY) * (Y - baseY) + (Z - baseZ) * (Z - baseZ));
		//std::cout << "dist : " << dist << std::endl;

		true_seconds = second + minut * 60;// +hour * 3600;

	}
	else {
		end = true;
		return false;
	}
	return true;
}
