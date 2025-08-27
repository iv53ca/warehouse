#ifndef LUFTERA_FULL_CONFIG_GUARD
#define LUFTERA_FULL_CONFIG_GUARD

#include "MyConfig.hpp"
#include <string>
#include <vector>
#include "../external/toml.hpp"

struct FullConfig{
    double sensor1, sensor2, sensor3;
    double FirstLidarAlfa, FirstLidarBeta, FirstLidarGamma, FirstLidarX, FirstLidarY, FirstLidarZ;
    double SecondLidarAlfa, SecondLidarBeta, SecondLidarGamma, SecondLidarX, SecondLidarY, SecondLidarZ;
    double SurveyorAlfa, SurveyorBeta, SurveyorGamma, SurveyorX, SurveyorY, SurveyorZ;
    double cut1Xlow, cut1Xhigh, cut1Ylow, cut1Yhigh, cut1Zlow, cut1Zhigh;
    double cut2Xlow, cut2Xhigh, cut2Ylow, cut2Yhigh, cut2Zlow, cut2Zhigh;
    double gridstep1, magicvolume1;
    double gridstep2, magicvolume2;
    double sklad1density, sklad2density;
    MyConfig conf;
    MyConfig conf2;

    // returns true in case of error
    bool init(std::string path_to_toml_config = "config.toml", bool loudOutput = true){
        
        auto config = toml::parse_file( "config.toml" );

        sensor1 = config["odo"]["sensor1"].value<double>().value();
        sensor2 = config["odo"]["sensor2"].value<double>().value();
        sensor3 = config["odo"]["sensor3"].value<double>().value();
    
        FirstLidarAlfa =    config["first_lidar_cloud"]["alpha"].value<double>().value();
        FirstLidarBeta =    config["first_lidar_cloud"]["betta"].value<double>().value();
        FirstLidarGamma =   config["first_lidar_cloud"]["gamma"].value<double>().value();
        FirstLidarX =       config["first_lidar_cloud"]["x"].value<double>().value();
        FirstLidarY =       config["first_lidar_cloud"]["y"].value<double>().value();
        FirstLidarZ =       config["first_lidar_cloud"]["z"].value<double>().value();
    
        SecondLidarAlfa =   config["second_lidar_cloud"]["alpha"].value<double>().value();
        SecondLidarBeta =   config["second_lidar_cloud"]["betta"].value<double>().value();
        SecondLidarGamma =  config["second_lidar_cloud"]["gamma"].value<double>().value();
        SecondLidarX =      config["second_lidar_cloud"]["x"].value<double>().value();
        SecondLidarY =      config["second_lidar_cloud"]["y"].value<double>().value();
        SecondLidarZ =      config["second_lidar_cloud"]["z"].value<double>().value();
    
        SurveyorAlfa =  config["surveyor"]["alpha"].value<double>().value();
        SurveyorBeta =  config["surveyor"]["betta"].value<double>().value();
        SurveyorGamma = config["surveyor"]["gamma"].value<double>().value();
        SurveyorX =     config["surveyor"]["x"].value<double>().value();
        SurveyorY =     config["surveyor"]["y"].value<double>().value();
        SurveyorZ =     config["surveyor"]["z"].value<double>().value();
    
        cut1Xlow  = config["zone_1"]["cut_x"][0].value<double>().value();
        cut1Xhigh = config["zone_1"]["cut_x"][1].value<double>().value();
        cut1Ylow  = config["zone_1"]["cut_y"][0].value<double>().value();
        cut1Yhigh = config["zone_1"]["cut_y"][1].value<double>().value();
        cut1Zlow  = config["zone_1"]["cut_z"][0].value<double>().value();
        cut1Zhigh = config["zone_1"]["cut_z"][1].value<double>().value();
    
        cut2Xlow  = config["zone_2"]["cut_x"][0].value<double>().value();
        cut2Xhigh = config["zone_2"]["cut_x"][1].value<double>().value();
        cut2Ylow  = config["zone_2"]["cut_y"][0].value<double>().value();
        cut2Yhigh = config["zone_2"]["cut_y"][1].value<double>().value();
        cut2Zlow  = config["zone_2"]["cut_z"][0].value<double>().value();
        cut2Zhigh = config["zone_2"]["cut_z"][1].value<double>().value();
    
        gridstep1     = config["zone_1"]["grid_step"].value<double>().value();
        magicvolume1  = config["zone_1"]["magic_volume"].value<double>().value();
        gridstep2     = config["zone_2"]["grid_step"].value<double>().value();
        magicvolume2  = config["zone_2"]["magic_volume"].value<double>().value();
        sklad1density = config["zone_1"]["density"].value<double>().value();
        sklad2density = config["zone_2"]["density"].value<double>().value();
    
        conf.conf.pcapParams.roll       = config["lidar_1"]["roll"].value<double>().value();
        conf.conf.pcapParams.pitch      = config["lidar_1"]["pitch"].value<double>().value();
        conf.conf.pcapParams.heading    = config["lidar_1"]["heading"].value<double>().value();
        conf.conf.pcapParams.magicWheel = config["odo"]["magic_wheel"].value<double>().value();
        conf2.conf.pcapParams.roll      = config["lidar_2"]["roll"].value<double>().value();
        conf2.conf.pcapParams.pitch     = config["lidar_2"]["pitch"].value<double>().value();
        conf2.conf.pcapParams.heading   = config["lidar_2"]["heading"].value<double>().value();
        conf2.conf.pcapParams.magicWheel= config["odo"]["magic_wheel"].value<double>().value();


        if(loudOutput){
            std::cout << "TOML TEST:"
            << "\nsensor1 = " <<            sensor1
            << "\nsensor2 = " <<            sensor2
            << "\nsensor3 = " <<            sensor3
            << "\nFirstLidarAlfa = " <<     FirstLidarAlfa
            << "\nFirstLidarBeta = " <<     FirstLidarBeta
            << "\nFirstLidarGamma = " <<    FirstLidarGamma
            << "\nFirstLidarX = " <<        FirstLidarX
            << "\nFirstLidarY = " <<        FirstLidarY
            << "\nFirstLidarZ = " <<        FirstLidarZ
            << "\nSecondLidarAlfa = " <<    SecondLidarAlfa
            << "\nSecondLidarBeta = " <<    SecondLidarBeta
            << "\nSecondLidarGamma = " <<   SecondLidarGamma
            << "\nSecondLidarX = " <<       SecondLidarX
            << "\nSecondLidarY = " <<       SecondLidarY
            << "\nSecondLidarZ = " <<       SecondLidarZ
            << "\nSurveyorAlfa = " <<       SurveyorAlfa
            << "\nSurveyorBeta = " <<       SurveyorBeta
            << "\nSurveyorGamma = " <<      SurveyorGamma
            << "\nSurveyorX = " <<          SurveyorX
            << "\nSurveyorY = " <<          SurveyorY
            << "\nSurveyorZ = " <<          SurveyorZ
            << "\ncut1Xlow = " <<           cut1Xlow
            << "\ncut1Xhigh = " <<          cut1Xhigh
            << "\ncut1Ylow = " <<           cut1Ylow
            << "\ncut1Yhigh = " <<          cut1Yhigh
            << "\ncut1Zlow = " <<           cut1Zlow
            << "\ncut1Zhigh = " <<          cut1Zhigh
            << "\ncut2Xlow = " <<           cut2Xlow
            << "\ncut2Xhigh = " <<          cut2Xhigh
            << "\ncut2Ylow = " <<           cut2Ylow
            << "\ncut2Yhigh = " <<          cut2Yhigh
            << "\ncut2Zlow = " <<           cut2Zlow
            << "\ncut2Zhigh = " <<          cut2Zhigh
            << "\ngridstep1 = " <<          gridstep1
            << "\nmagicvolume1 = " <<       magicvolume1
            << "\ngridstep2 = " <<          gridstep2
            << "\nmagicvolume2 = " <<       magicvolume2
            << "\nsklad1density = " <<      sklad1density
            << "\nsklad2density = " <<      sklad2density
            << "\nconf.conf.pcapParams.roll = "         << conf.conf.pcapParams.roll
            << "\nconf.conf.pcapParams.pitch = "        << conf.conf.pcapParams.pitch
            << "\nconf.conf.pcapParams.heading = "      << conf.conf.pcapParams.heading
            << "\nconf.conf.pcapParams.magicWheel = "   << conf.conf.pcapParams.magicWheel
            << "\nconf2.conf.pcapParams.roll = "        << conf2.conf.pcapParams.roll
            << "\nconf2.conf.pcapParams.pitch = "       << conf2.conf.pcapParams.pitch
            << "\nconf2.conf.pcapParams.heading = "     << conf2.conf.pcapParams.heading
            << "\nconf2.conf.pcapParams.magicWheel = "  << conf2.conf.pcapParams.magicWheel
            << std::endl;
        }
    
        return false;
    }
};

#endif //LUFTERA_FULL_CONFIG_GUARD