cmake_minimum_required (VERSION 3.28.3)
project (wlipc_basicpingpong_linux CXX)

add_executable (${PROJECT_NAME} main.cpp)
target_include_directories (${PROJECT_NAME} PRIVATE ../include)

add_executable (${PROJECT_NAME}_control control.cpp)
target_include_directories (${PROJECT_NAME}_control PRIVATE ../include)
target_compile_features (${PROJECT_NAME}_control PRIVATE cxx_std_20)