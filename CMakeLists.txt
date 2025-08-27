if (CMAKE_TOOLCHAIN_FILE)
    message(STATUS "Using toolchain file: ${CMAKE_TOOLCHAIN_FILE}")
endif()

set(CMAKE_CXX_STANDARD 17)

cmake_minimum_required(VERSION 3.15.0)

project(LufteraCloudMaker VERSION 0.1.0)

# Включить поддержку MinGW при необходимости
# include(toolchainMinGW.cmake) # for crosscompile

if (WIN32)
    # Windows (MinGW, MSVC)
    set(CMAKE_CXX_STANDARD_LIBRARIES "-static-libgcc -static-libstdc++ -lwsock32 -lws2_32 ${CMAKE_CXX_STANDARD_LIBRARIES}")
elseif (APPLE)
    # macOS
    set(CMAKE_CXX_STANDARD_LIBRARIES "${CMAKE_CXX_STANDARD_LIBRARIES}")
elseif (UNIX)
    # Linux
    set(CMAKE_CXX_STANDARD_LIBRARIES "${CMAKE_CXX_STANDARD_LIBRARIES}")
endif()

# Опции для MinGW
if (MINGW)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static -static-libgcc -static-libstdc++ -lwinpthread")
endif()

file(GLOB_RECURSE SOURCES RELATIVE ${CMAKE_SOURCE_DIR} "src/*.cpp")

add_executable(LufteraCloudMaker src/main.cpp ${SOURCES})

target_link_libraries(LufteraCloudMaker ${CMAKE_CXX_STANDARD_LIBRARIES})