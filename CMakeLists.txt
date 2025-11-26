cmake_minimum_required(VERSION 4.0)
project(lab_converter)

set(CMAKE_CXX_STANDARD 26)

add_executable(lab_converter main.cpp
        include/header.hpp
        src/rpn.cpp)
