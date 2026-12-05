cmake_minimum_required(VERSION 3.16)
project(WartegIn)

set(CMAKE_CXX_STANDARD 14)

include_directories(header)

add_executable(WartegIn
        src/header/models.h
        src/header/app_data.h
        src/header/utils.h
        src/customer/customer.h
        src/customer/customer.cpp
        src/admin/admin.h
        src/admin/admin.cpp
        src/utils/app_data.cpp
        src/utils/utils.cpp
        main.cpp)
