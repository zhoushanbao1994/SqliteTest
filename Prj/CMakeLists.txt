# 指定使用的 cmake 的最低版本
cmake_minimum_required(VERSION 3.10)

# 工程名
project(sqlite_test)

# 设置编译器
include(../toolchain.cmake)

# 指定可执行文件名
set(EXECUTABLE_NAME SqliteTest)

# 指定安装路径
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "install/")
    message(STATUS "CMAKE_INSTALL_PREFIX-: ${CMAKE_INSTALL_PREFIX}")
else()
    message(STATUS "CMAKE_INSTALL_PREFIX: ${CMAKE_INSTALL_PREFIX}")
endif()

# 指定头文件搜索路径
include_directories("${PROJECT_SOURCE_DIR}/include")

# 使用 aux_source_directory 搜索 xxxx 目录下的源文件
#aux_source_directory(${CMAKE_CURRENT_SOURCE_DIR}/xxxx SRC_LIST)
## 使用 file 搜索 xxxx 目录下的源文件
file(GLOB SRC_LIST ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
file(GLOB HEAD_LIST ${CMAKE_CURRENT_SOURCE_DIR}/*.h)

# 设置指定的C++编译器版本是必须的，如果不设置，或者为OFF，则指定版本不可用时，会使用上一版本。
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# 指定为C++11 版本
set(CMAKE_CXX_STANDARD 11)

# 指定可执行文件路径
SET(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

# 指定运行时，查找库文件的路径
SET(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)
SET(CMAKE_INSTALL_RPATH "\${ORIGIN}/lib") # ORIGIN指运行文件所在目录


## 包含静态库路径
#link_directories(${PROJECT_SOURCE_DIR}/../../Prj/build/install/lib)
## 链接静态库
#link_libraries(xxxx)

# 指定要链接的动态库的路径
link_directories(${PROJECT_SOURCE_DIR}/lib)

# 添加并指定最终生成的可执行程序名
add_executable(${EXECUTABLE_NAME} ${SRC_LIST})

# 指定可执行程序要链接的动态库名字
target_link_libraries(${EXECUTABLE_NAME} pthread sqlite3)

# 安装可执行文件，安装到<prefix>/bin
install(TARGETS ${EXECUTABLE_NAME}
    RUNTIME DESTINATION bin)

