cmake_minimum_required(VERSION 3.24)

project(symulator_automatu LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(domena STATIC src/domena/automat.cpp)
target_include_directories(domena PUBLIC src/domena)

add_executable(automat
    src/aplikacja/main.cpp
    src/aplikacja/terminal.cpp
)
target_link_libraries(automat PRIVATE domena)

include(CTest)

if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.8.1
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(Catch2)

    add_executable(automat_tests
        tests/infrastruktura_test.cpp
        tests/asortyment_test.cpp
        tests/wplaty_test.cpp
        tests/transakcja_test.cpp
    )
    target_link_libraries(automat_tests PRIVATE domena Catch2::Catch2WithMain)

    include("${catch2_SOURCE_DIR}/extras/Catch.cmake")
    catch_discover_tests(automat_tests)
endif()
