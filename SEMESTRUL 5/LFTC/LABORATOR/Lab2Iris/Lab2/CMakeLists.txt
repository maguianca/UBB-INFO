cmake_minimum_required(VERSION 3.27)
project(Lab2)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(Lab2
        include/automat.hpp
        include/reader.hpp
        src/automat.cpp
        src/main.cpp
        src/reader.cpp)
