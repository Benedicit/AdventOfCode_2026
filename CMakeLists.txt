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
        Day10.h
        common.h
)

target_compile_options(
        AdventOfCode_2026 PRIVATE
        -O3
)

if (MINGW)
    target_link_libraries(AdventOfCode_2026 PRIVATE stdc++exp)
endif ()

# Use an installed Z3 (vcpkg, Homebrew, distro package, ...) if CMake can find
# one, otherwise download and build it from source as a static library.
set(Z3_MIN_VERSION 4.15.3)
find_package(Z3 ${Z3_MIN_VERSION} CONFIG QUIET)

if (Z3_FOUND)
    message(STATUS "Using installed Z3 ${Z3_VERSION_STRING}")
else ()
    message(STATUS "Z3 not found, building Z3 4.16.0 from source")
    include(FetchContent)

    set(Z3_BUILD_LIBZ3_SHARED      OFF CACHE BOOL "" FORCE)
    set(Z3_BUILD_EXECUTABLE        OFF CACHE BOOL "" FORCE)
    set(Z3_BUILD_TEST_EXECUTABLES  OFF CACHE BOOL "" FORCE)
    set(Z3_ENABLE_EXAMPLE_TARGETS  OFF CACHE BOOL "" FORCE)
    set(Z3_BUILD_PYTHON_BINDINGS   OFF CACHE BOOL "" FORCE)
    set(Z3_BUILD_DOCUMENTATION     OFF CACHE BOOL "" FORCE)
    set(Z3_INCLUDE_GIT_HASH        OFF CACHE BOOL "" FORCE)
    set(Z3_INCLUDE_GIT_DESCRIBE    OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(Z3
            URL https://github.com/Z3Prover/z3/archive/refs/tags/z3-4.16.0.tar.gz
            URL_HASH SHA256=c68c3e5e4810b16126b8cb4c47eee85c1ac3e24a81914c8e371b40de9dd33ac7
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )

    # Always build Z3 itself optimized: a Debug Z3 is extremely slow.
    set(_aoc_saved_build_type "${CMAKE_BUILD_TYPE}")
    if (NOT CMAKE_CONFIGURATION_TYPES)
        set(CMAKE_BUILD_TYPE Release)
    endif ()
    FetchContent_MakeAvailable(Z3)
    set(CMAKE_BUILD_TYPE "${_aoc_saved_build_type}")

    target_include_directories(libz3 INTERFACE $<BUILD_INTERFACE:${z3_SOURCE_DIR}/src/api/c++>)
    add_library(z3::libz3 ALIAS libz3)
endif ()

target_link_libraries(AdventOfCode_2026 PRIVATE z3::libz3)
