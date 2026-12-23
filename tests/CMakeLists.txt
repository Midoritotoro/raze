cmake_minimum_required(VERSION 3.28  FATAL_ERROR)

project(razeTests LANGUAGES CXX)

set(raze_DIR "${CMAKE_CURRENT_LIST_DIR}/../out/build")

if(NOT DEFINED CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 23)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raze)


add_subdirectory(algorithm)
add_subdirectory(concurrency)
add_subdirectory(math)
add_subdirectory(meta)
add_subdirectory(vx)