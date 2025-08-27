#ifndef POINT_DEFINITION_FILE_GUARD
#define POINT_DEFINITION_FILE_GUARD

#include <cstdint>
#include <array>

class lidarPoint{


private:
    std::array<double, 3> xyz;
    uint8_t reflectivity;
};





#endif//POINT_DEFINITION_FILE_GUARD