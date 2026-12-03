cmake_minimum_required(VERSION 4.3)
project(WartegIn)

set(CMAKE_CXX_STANDARD 14)

include_directories(headerDirectory)

add_executable(WartegIn
        headerDirectory/utils.h
        utils/utils.cpp
        main.cpp)
