cmake_minimum_required(VERSION 4.0)
project(AdventOfCode_2026)

set(CMAKE_CXX_STANDARD 23)

include_directories(.)

add_executable(AdventOfCode_2026
        Day1.h
        main.cpp
        Day2.h
        Day3.h
        Day4.h
        Day5.h
        Day6.h
        Day7.h
        Day8.h
        Day9.h
)

target_compile_options(
        AdventOfCode_2026 PRIVATE
        -O0
        -g
)

if (MINGW)
    target_link_libraries(AdventOfCode_2026 PRIVATE stdc++exp)
endif ()
