cmake_minimum_required(VERSION 3.16)
project(WartegIn)

set(CMAKE_CXX_STANDARD 14)

include_directories(header)

add_executable(WartegIn
        header/utils.h
        utils/utils.cpp
        main.cpp)
