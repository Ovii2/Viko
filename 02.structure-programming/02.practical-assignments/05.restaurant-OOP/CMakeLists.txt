cmake_minimum_required(VERSION 3.29.6)
project(05_restaurant_OOP)

set(CMAKE_CXX_STANDARD 23)

add_executable(05_restaurant_OOP main.cpp
        MenuItem.h)

if (MSVC)
    target_compile_options(05_restaurant_OOP PRIVATE /utf-8)
endif ()