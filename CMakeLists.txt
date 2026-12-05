cmake_minimum_required(VERSION 3.16)
project(WartegIn)

set(CMAKE_CXX_STANDARD 14)

include_directories(header)

add_executable(WartegIn
        header/models.h
        header/app_data.h
        header/utils.h
        customer/customer.h
        customer/customer.cpp
        admin/admin.h
        admin/admin.cpp
        utils/app_data.cpp
        utils/utils.cpp
        main.cpp)
