set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR ppc64le)

set(RAZE_CLANG_VERSION "" CACHE STRING "Optional Clang version suffix (e.g. 19, 20, 21)")
set(RAZE_PPC64LE_TARGET_TRIPLE "powerpc64le-linux-gnu" CACHE STRING "Clang target triple for PPC64LE")

if(NOT CMAKE_C_COMPILER OR NOT CMAKE_CXX_COMPILER)
    set(_raze_c "")
    set(_raze_cxx "")

    if(RAZE_CLANG_VERSION)
        set(_raze_clang_suffixes "-${RAZE_CLANG_VERSION}")
    else()
        set(_raze_clang_suffixes "-21" "-20" "-19" "-18" "")
    endif()

    foreach(_suffix IN LISTS _raze_clang_suffixes)
        find_program(_cand_cxx NAMES "clang++${_suffix}" NO_CACHE)
        find_program(_cand_c   NAMES "clang${_suffix}"   NO_CACHE)
        if(_cand_cxx AND _cand_c)
            set(_raze_cxx "${_cand_cxx}")
            set(_raze_c   "${_cand_c}")
            break()
        endif()
    endforeach()

    if(NOT _raze_cxx OR NOT _raze_c)
        message(FATAL_ERROR
            "Could not find clang/clang++ for PPC64LE cross-compilation. "
            "Install clang (18+) or pass -DCMAKE_C_COMPILER / -DCMAKE_CXX_COMPILER."
        )
    endif()

    set(CMAKE_C_COMPILER   "${_raze_c}"   CACHE FILEPATH "PPC64LE C compiler (Clang)" FORCE)
    set(CMAKE_CXX_COMPILER "${_raze_cxx}" CACHE FILEPATH "PPC64LE C++ compiler (Clang)" FORCE)
endif()

set(CMAKE_C_COMPILER_TARGET   "${RAZE_PPC64LE_TARGET_TRIPLE}")
set(CMAKE_CXX_COMPILER_TARGET "${RAZE_PPC64LE_TARGET_TRIPLE}")

find_program(_raze_lld NAMES ld.lld lld NO_CACHE)
if(_raze_lld)
    string(APPEND CMAKE_EXE_LINKER_FLAGS_INIT    " -fuse-ld=lld")
    string(APPEND CMAKE_SHARED_LINKER_FLAGS_INIT " -fuse-ld=lld")
    string(APPEND CMAKE_MODULE_LINKER_FLAGS_INIT " -fuse-ld=lld")
endif()

set(_raze_detected_qemu_sysroot "")
if(EXISTS "/usr/powerpc64le-linux-gnu")
    list(APPEND CMAKE_FIND_ROOT_PATH "/usr/powerpc64le-linux-gnu")
    set(_raze_detected_qemu_sysroot "/usr/powerpc64le-linux-gnu")
endif()

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

set(RAZE_USE_QEMU ON CACHE BOOL "Run unit tests through QEMU user-mode emulator")

if(NOT RAZE_QEMU_EXECUTABLE)
    find_program(_raze_qemu_bin NAMES qemu-ppc64le qemu-ppc64le-static NO_CACHE)
    if(_raze_qemu_bin)
        set(RAZE_QEMU_EXECUTABLE "${_raze_qemu_bin}" CACHE FILEPATH "Path to qemu-ppc64le")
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
    list(APPEND _raze_emu -cpu power10)
    set(CMAKE_CROSSCOMPILING_EMULATOR "${_raze_emu}" CACHE STRING "Default QEMU emulator for CMake")
endif()