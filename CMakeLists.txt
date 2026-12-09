cmake_minimum_required(VERSION 3.24)

project(symulator_automatu LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(automat src/aplikacja/main.cpp)

include(CTest)
