cmake_minimum_required(VERSION 3.28 FATAL_ERROR)

project(razeTestsAlgorithm LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_VERBOSE_MAKEFILE ON)

if(PROJECT_IS_TOP_LEVEL)
    set(raze_DIR "${CMAKE_CURRENT_LIST_DIR}/../../out/build")
    find_package(raze REQUIRED COMPONENTS raze)
endif()

include(
    ${CMAKE_CURRENT_LIST_DIR}/../../cmake/tools/GenerateTest.cmake
)

enable_testing()

if(NOT DEFINED CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 23)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
endif()

add_custom_target(unit.algorithm)
add_custom_target(algorithm)
add_dependencies(unit.algorithm algorithm)

raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "replace/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "batch/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "fill/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "transform/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "find/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "swap/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "remove/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "order/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "copy/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "extreme/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "partition/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "heap/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "binary_search/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "set/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "sort/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "fold/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "numeric/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "uninitialized/*.cpp" unit.algorithm)
raze_glob_default_arch_unit("algorithm" ${CMAKE_CURRENT_SOURCE_DIR} "parallel/*.cpp" unit.algorithm)