cmake_minimum_required (VERSION 3.28.3)
project (wlipc_basicpingpong_windows CXX)

add_executable (${PROJECT_NAME} main.cpp)
target_include_directories (${PROJECT_NAME} PRIVATE ../include)