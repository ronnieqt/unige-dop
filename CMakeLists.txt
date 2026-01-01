# Minimum required version of CMake
cmake_minimum_required(VERSION 3.10)

# Project name and language
project(dop LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compilation database
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Add the executable from a single source file
add_executable(intro modern.cpp)
add_executable(comptime compile_time.cpp)
# add_executable(soa soa.cpp)
add_executable(algo algorithms.cpp)
add_executable(laplace laplace.cpp)
target_link_libraries(laplace PRIVATE tbb)
