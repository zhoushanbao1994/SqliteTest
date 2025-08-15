set(CMAKE_SYSTEM_NAME Linux)

## 默认编译器
#set(CMAKE_SYSTEM_PROCESSOR x86_64)
#set(CMAKE_CXX_COMPILER "g++" CACHE INTERNAL "Compiler")
#set(CMAKE_C_COMPILER "gcc" CACHE INTERNAL "Compiler")

## AM4372使用以下编译器
#set(CMAKE_SYSTEM_PROCESSOR arm)
#set(CMAKE_CXX_COMPILER "/opt/am4372/gcc-linaro-5.5.0-2017.10-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-g++" CACHE INTERNAL "Compiler")
#set(CMAKE_C_COMPILER "/opt/am4372/gcc-linaro-5.5.0-2017.10-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-gcc" CACHE INTERNAL "Compiler")

# RK3568使用以下编译器
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_CXX_COMPILER "/opt/rk3568/gcc-arm-9.2-2019.12-x86_64-aarch64-none-linux-gnu/bin/aarch64-none-linux-gnu-g++" CACHE INTERNAL "Compiler")
set(CMAKE_C_COMPILER "/opt/rk3568/gcc-arm-9.2-2019.12-x86_64-aarch64-none-linux-gnu/bin/aarch64-none-linux-gnu-gcc" CACHE INTERNAL "Compiler")

## T113使用以下编译器
#set(CMAKE_SYSTEM_PROCESSOR arm)
#set(CMAKE_CXX_COMPILER "/opt/t113/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-g++" CACHE INTERNAL "Compiler")
#set(CMAKE_C_COMPILER "/opt/t113/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-gcc" CACHE INTERNAL "Compiler")
#add_definitions(-DENABLE_BOARD_GET_AUTH)