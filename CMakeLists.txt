cmake_minimum_required(VERSION 3.28 FATAL_ERROR)

project(raze
    VERSION 1.0.0
    DESCRIPTION "RAZE"
    LANGUAGES C CXX
)

if(NOT DEFINED CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 23)
endif()

set(RAZE_TARGET_CXX_STD 20)
if(CMAKE_CXX_STANDARD GREATER_EQUAL 23)
    set(RAZE_TARGET_CXX_STD 23)
endif()

set(RAZE_HAS_CXX_FEATURE TRUE)
if(CMAKE_CXX_COMPILER_ID STREQUAL "NVHPC" AND NOT ("cxx_std_${RAZE_TARGET_CXX_STD}" IN_LIST CMAKE_CXX_COMPILE_FEATURES))
    set(RAZE_HAS_CXX_FEATURE FALSE)
    set(CMAKE_CXX_STANDARD_REQUIRED OFF)
    add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-std=c++${RAZE_TARGET_CXX_STD}>)
else()
    set(CMAKE_CXX_STANDARD ${RAZE_TARGET_CXX_STD})
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif()

set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT EMSCRIPTEN)
    set(CLANG_DEFAULT_RTLIB compiler-rt)
endif()

include(CMakePackageConfigHelpers)
include(CheckCXXCompilerFlag)

if(NOT DEFINED CMAKE_INSTALL_LIBDIR)
    set(CMAKE_INSTALL_LIBDIR "lib")
endif()

if(NOT DEFINED CMAKE_INSTALL_BINDIR)
    set(CMAKE_INSTALL_BINDIR "bin")
endif()

if(NOT DEFINED CMAKE_INSTALL_INCLUDEDIR)
    set(CMAKE_INSTALL_INCLUDEDIR "include")
endif()

set(CMAKE_VERBOSE_MAKEFILE OFF)
include(cmake/tools/ClangRtBuiltins.cmake)

option(
    RAZE_INSTALL
    "Install RAZE"
    ${PROJECT_IS_TOP_LEVEL}
)

set(
    RAZE_INSTALL_CMAKE_DIR
    "${CMAKE_INSTALL_LIBDIR}/cmake/raze"
)

set(RAZE_PUBLIC_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/raze/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/raze/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/raze/*.inl
)

file(
    GLOB_RECURSE RAZE_PUBLIC_HEADERS
    CONFIGURE_DEPENDS
    ${RAZE_PUBLIC_HEADERS}
)

find_package(Python3 COMPONENTS Interpreter QUIET)

if(Python3_Interpreter_FOUND)
    execute_process(
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/scripts/SyncTargetGuards.py"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        RESULT_VARIABLE _raze_guards_res
    )
    if(NOT _raze_guards_res EQUAL 0)
        message(WARNING "[raze] SyncTargetGuards.py exited with code ${_raze_guards_res}")
    endif()

    add_custom_target(raze_sync_guards
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/scripts/SyncTargetGuards.py"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "Syncing raze target include guards and ResetTargetGuards.h"
        VERBATIM
    )
endif()

add_library(raze INTERFACE)
add_library(raze::raze ALIAS raze)

if(RAZE_HAS_CXX_FEATURE)
    target_compile_features(
        raze
        INTERFACE
        cxx_std_20
    )
elseif("cxx_std_20" IN_LIST CMAKE_CXX_COMPILE_FEATURES)
    target_compile_features(
        raze
        INTERFACE
        cxx_std_20
    )
else()
    target_compile_options(
        raze
        INTERFACE
        $<$<COMPILE_LANGUAGE:CXX>:-std=c++20>
    )
endif()

target_include_directories(
    raze
    INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

set_target_properties(
    raze
    PROPERTIES
    EXPORT_NAME raze
)

if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(
        raze
        INTERFACE
        /bigobj
        /permissive-
        /utf-8
        /Zc:__cplusplus
        /nologo
    )
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(
        raze
        INTERFACE
        $<$<BOOL:${RAZE_WARNINGS_AS_ERRORS}>:-Werror>
        -fdiagnostics-color=always
        -Wno-attributes
        -Wno-ignored-attributes
        -Wno-unused-parameter
        -Wno-unused-variable
        -Wno-unused-but-set-variable
        -Wno-unused-function
        -Wno-unused-local-typedefs
        -Wno-unknown-pragmas
        -Wno-psabi
        $<$<COMPILE_LANGUAGE:CXX>:--param=sra-max-scalarization-size-Ospeed=4096>
    )
    target_compile_definitions(raze INTERFACE RAZE_GCC_SRA_LARGE_LIMIT=1)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "NVHPC")
    target_compile_options(
        raze
        INTERFACE
        -noswitcherror
        --diag_suppress=unnamed_require_expr_param,not_used_in_template_function_params,integer_sign_change,declared_but_not_referenced
    )
else()
    target_compile_options(
        raze
        INTERFACE
        $<$<BOOL:${RAZE_WARNINGS_AS_ERRORS}>:-Werror>
        -fdiagnostics-color=always
        -Wno-reserved-macro-identifier
        -Wno-attributes
        -Wno-unknown-attributes
        -Wno-ignored-attributes
        -Wno-unused-parameter
        -Wno-unused-variable
        -Wno-unused-but-set-variable
        -Wno-unused-function
        -Wno-unused-local-typedef
        -Wno-unknown-pragmas
        -Wno-psabi
    )
endif()

raze_link_clang_rt_builtins(raze)

if(NOT EMSCRIPTEN)
    find_package(Threads QUIET)
    if(Threads_FOUND)
        target_link_libraries(raze INTERFACE Threads::Threads)
    endif()
endif()

message(STATUS "RAZE compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "RAZE system processor: ${CMAKE_SYSTEM_PROCESSOR}")

if(PROJECT_IS_TOP_LEVEL)
    include(CTest)

    option(RAZE_BUILD_TESTS "Build unit tests" ON)
    option(RAZE_BUILD_BENCHMARKS "Build benchmarks" OFF)

    if(RAZE_BUILD_TESTS)
        add_subdirectory(tests)
    endif()

    if(RAZE_BUILD_BENCHMARKS)
        add_subdirectory(benchmarks)
    endif()
endif()
if(RAZE_INSTALL AND NOT CMAKE_SKIP_INSTALL_RULES)
    include(cmake/Util_InstallRules.cmake)
endif()