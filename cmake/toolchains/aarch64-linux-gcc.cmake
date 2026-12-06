set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(RAZE_AARCH64_TOOLCHAIN_PREFIX "" CACHE STRING "Optional cross-compiler prefix (e.g. aarch64-linux-gnu-)")
set(RAZE_AARCH64_GCC_VERSION "" CACHE STRING "Optional GCC version suffix (e.g. 14, 15)")

if(NOT CMAKE_C_COMPILER OR NOT CMAKE_CXX_COMPILER)
    set(_raze_c "")
    set(_raze_cxx "")

    if(RAZE_AARCH64_GCC_VERSION)
        set(_raze_gcc_suffixes "-${RAZE_AARCH64_GCC_VERSION}")
    else()
        set(_raze_gcc_suffixes "-16" "-15" "-14" "")
    endif()

    set(_raze_prefixes "aarch64-linux-gnu-" "aarch64-none-linux-gnu-")
    if(RAZE_AARCH64_TOOLCHAIN_PREFIX)
        list(PREPEND _raze_prefixes "${RAZE_AARCH64_TOOLCHAIN_PREFIX}")
    endif()

    foreach(_prefix IN LISTS _raze_prefixes)
        foreach(_suffix IN LISTS _raze_gcc_suffixes)
            find_program(_cand_cxx NAMES "${_prefix}g++${_suffix}" NO_CACHE)
            find_program(_cand_c   NAMES "${_prefix}gcc${_suffix}" NO_CACHE)
            if(_cand_cxx AND _cand_c)
                set(_raze_cxx "${_cand_cxx}")
                set(_raze_c   "${_cand_c}")
                break()
            endif()
        endforeach()
        if(_raze_cxx)
            break()
        endif()
    endforeach()

    if(NOT _raze_cxx OR NOT _raze_c)
        message(FATAL_ERROR
            "Could not find aarch64 GCC cross-compiler (tried prefixes: ${_raze_prefixes}). "
            "Install e.g. 'g++-14-aarch64-linux-gnu' or pass -DCMAKE_C_COMPILER / -DCMAKE_CXX_COMPILER."
        )
    endif()

    set(CMAKE_C_COMPILER   "${_raze_c}"   CACHE FILEPATH "AArch64 C compiler" FORCE)
    set(CMAKE_CXX_COMPILER "${_raze_cxx}" CACHE FILEPATH "AArch64 C++ compiler" FORCE)
endif()

execute_process(
    COMMAND "${CMAKE_C_COMPILER}" -print-sysroot
    OUTPUT_VARIABLE _raze_gcc_sysroot
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
    RESULT_VARIABLE _raze_sysroot_rc
)

set(_raze_detected_qemu_sysroot "")
if(_raze_sysroot_rc EQUAL 0 AND _raze_gcc_sysroot AND NOT _raze_gcc_sysroot STREQUAL "/" AND EXISTS "${_raze_gcc_sysroot}")
    set(CMAKE_SYSROOT "${_raze_gcc_sysroot}" CACHE PATH "AArch64 sysroot")
    list(APPEND CMAKE_FIND_ROOT_PATH "${_raze_gcc_sysroot}")
    set(_raze_detected_qemu_sysroot "${_raze_gcc_sysroot}")
else()
    execute_process(
        COMMAND "${CMAKE_C_COMPILER}" -print-file-name=libc.so.6
        OUTPUT_VARIABLE _raze_libc_path
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
        RESULT_VARIABLE _raze_libc_rc
    )
    if(_raze_libc_rc EQUAL 0 AND IS_ABSOLUTE "${_raze_libc_path}" AND EXISTS "${_raze_libc_path}")
        get_filename_component(_raze_libc_real "${_raze_libc_path}" REALPATH)
        get_filename_component(_raze_lib_dir   "${_raze_libc_real}" DIRECTORY)
        get_filename_component(_raze_detected_qemu_sysroot "${_raze_lib_dir}" DIRECTORY)
        if(_raze_detected_qemu_sysroot STREQUAL "/")
            set(_raze_detected_qemu_sysroot "")
        endif()
    endif()

    if(NOT _raze_detected_qemu_sysroot AND EXISTS "/usr/aarch64-linux-gnu")
        set(_raze_detected_qemu_sysroot "/usr/aarch64-linux-gnu")
    endif()

    if(_raze_detected_qemu_sysroot)
        list(APPEND CMAKE_FIND_ROOT_PATH "${_raze_detected_qemu_sysroot}")
    endif()
endif()

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

set(RAZE_USE_QEMU ON CACHE BOOL "Run unit tests through QEMU user-mode emulator")

if(NOT RAZE_QEMU_EXECUTABLE)
    find_program(_raze_qemu_bin NAMES qemu-aarch64 qemu-aarch64-static NO_CACHE)
    if(_raze_qemu_bin)
        set(RAZE_QEMU_EXECUTABLE "${_raze_qemu_bin}" CACHE FILEPATH "Path to qemu-aarch64")
    endif()
endif()

if(NOT RAZE_QEMU_SYSROOT AND _raze_detected_qemu_sysroot)
    set(RAZE_QEMU_SYSROOT "${_raze_detected_qemu_sysroot}" CACHE PATH "Target sysroot for QEMU -L")
endif()

if(RAZE_QEMU_EXECUTABLE)
    set(_raze_emu "${RAZE_QEMU_EXECUTABLE}")
    if(RAZE_QEMU_SYSROOT AND NOT RAZE_QEMU_STATIC)
        list(APPEND _raze_emu -L "${RAZE_QEMU_SYSROOT}")
    endif()
    list(APPEND _raze_emu -cpu max)
    set(CMAKE_CROSSCOMPILING_EMULATOR "${_raze_emu}" CACHE STRING "Default QEMU emulator for CMake")
endif()