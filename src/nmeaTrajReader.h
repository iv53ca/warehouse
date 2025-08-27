/**
 * @file nmeaTrajReader.h
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief file for calss to read file with navigation information that is done in nmea GPGGA (prev. GPRMC) style
 * @version 0.1
 * @date 03-11-2022
 * 
 * @copyright Copyright (c) 2022 Luftera
 * 
 * this was builded from odometr reader for outside warehouse, so it has some unused parts
 */


#ifndef NMEATRAJREADER_GUARD
#define NMEATRAJREADER_GUARD


/*
				   |________|,|_|,|________|, ,|___________|, ,          ,|_____|
[ 17:59:45 ] GPRMC,125946.00,A,5113.5960787,N,05822.2893529,E,0.055,178.2,270222,0.0,E,A*34
			$GPRMC,hhmmss.sss,A,GGMM.MM,P,gggmm.mm,J,v.v,b.b,ddmmyy,x.x,n,m*hh<CR><LF>

Значение полей:

«GP» — идентификатор источника; в приведенном примере это GPS, «GL» — ГЛОНАСС, «GA» — Галилео, «GN» — ГЛОНАСС+GPS и т. п.
«RMC» — «Recommended Minimum sentence C»
«hhmmss.sss» — время фиксации местоположения по Всемирному координированному времени UTC: «hh» — часы, «mm» — минуты, «ss.sss» — секунды. Длина дробной части секунд варьируется. Лидирующие нули не опускаются.
«A» — статус: «A» — данные достоверны, «V» — недостоверны.
«GGMM.MM» — широта. 2 цифры градусов(«GG»), 2 цифры целых минут, точка и дробная часть минут переменной длины. Лидирующие нули не опускаются.
«P» — «N» для северной или «S» для южной широты.
«gggmm.mm» — долгота. 3 цифры градусов(«ggg»), 2 цифры целых минут, точка и дробная часть минут переменной длины. Лидирующие нули не опускаются.
«J» — «E» для восточной или «W» для западной долготы.
«v.v» — горизонтальная составляющая скорости относительно земли в узлах. Число с плавающей точкой. Целая и дробная части переменной длины.
«b.b» — путевой угол (направление скорости) в градусах. Число с плавающей точкой. Целая и дробная части переменной длины. Значение равное 0 соответствует движению на север, 90 — восток, 180 — юг, 270 — запад.
«ddmmyy» — дата: день месяца, месяц, последние 2 цифры года (ведущие нули обязательны).
«x.x» — магнитное склонение в градусах (часто отсутствует), рассчитанное по некоторой модели. Число с плавающей точкой. Целая и дробная части переменной длины.
«n» — направление магнитного склонения: для получения магнитного курса магнитное склонение необходимо «E» — вычесть, «W» — прибавить к истинному курсу.
«m» — индикатор режима: «A» — автономный, «D» — дифференциальный, «E» — аппроксимация, «N» — недостоверные данные (часто отсутствует, данное поле включая запятую отсутствует в старых версиях NMEA).
«hh» — контрольная сумма.
<CR> — байт равен 0x0D.
<LF> — байт равен 0x0A.

*/


#include<iostream>
#include<fstream>
#include<string>
#include<sstream>



/**
 * @brief calss to read navigation information from file in nmea GPGGA (prev. GPRMC) style
 * 
 */
class nmeaTrajReader
{
public:
	std::ifstream nmeaFile;
	std::string filename;

	std::string timestamp;
	std::string nmeaMsg;

	double dist{}; /**< calculated distance from base point (for open ait warehouse) */
	double ofset = 0; /**< ofset of odometr (for indoors warehouse) */
	int lineNumber{}; /**< current .txt file line number (because we read file by lines) */
	bool end = false; /**< flag of file end*/
	//_______
	bool stringErr = false; /**< flag of error in line parsing */
	//_______
	int day{}; /**< nmea day information */
	int month{}; /**< nmea month information */
	int year{}; /**< nmea year information */
	int hour{}; /**< nmea hour information */
	int minut{}; /**< nmea minut information */
	double second{}; /**< nmea second information */
	bool status = false; /**< nmea status('V' - false - untrusted; 'A' - true - trusted) */
	char fixType = '0'; /**< nmea fix type ('A' - autonomous; 'D' - differential; 'N' - untrusted) */
	int NumberOfSatellites = 0;
	double HDOP{}; /**< horizontal dilution of precision */
	double longitude{};
	double latitude{};
	double ellOnSea{}; /**< altitude above/below mean sea level */
	double hEll{}; /**< Height of geoid above WGS84 ellipsoid (altitude above *ground* level) */
	//_______
	double true_seconds{}; /**< gps seconds TOH (from Top Of the Hour) */
	//_______
	double baseX = 2099018.074826451; /**< base x coordinate to get distance*/
	double baseY = 3408065.975688941; /**< base y coordinate to get distance*/
	double baseZ = 4949537.233255777; /**< base z coordinate to get distance*/

	//_______

	explicit nmeaTrajReader(const std::string& filename, double odofset = 0.); /** constuctor  that needs filenam/full path and sets unused odometr ofset*/

	/**
	 * @brief read file .txt line and update all navigation information
	 * 
	 * @return true file not ended
	 * @return false file ended
	 */
	bool readLine();

	/**
	 * @brief close navigation file 
	 * 
	 * we need it because we need to re-read navigation file before this object destructs
	 */
	void close();

	/**
	 * @brief Set (x,y,z) base coordinats
	 * 
	 */
	void setBase(double, double, double);
	~nmeaTrajReader();


};




#endif // !NMEATRAJREADER_GUARD



