for Windows launch:

1. mkdir build 
2. cd build
3. cmake -DCMAKE_TOOLCHAIN_FILE=../toolchainMinGW.cmake -DCMAKE_BUILD_TYPE=Release ..
4. make

for MacOS launch:
1. mkdir build
2. cd build
3. cmake ..
4. make