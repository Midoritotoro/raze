include(CheckCXXCompilerFlag)

set(_raze_default_qemu ${CMAKE_CROSSCOMPILING})
if(EMSCRIPTEN)
    set(_raze_default_qemu OFF)
endif()
option(RAZE_USE_QEMU "Run unit tests through QEMU user-mode emulator" ${_raze_default_qemu})
option(RAZE_QEMU_STATIC "Link unit test executables statically when running under QEMU" OFF)

set(_raze_default_launchers ON)
if(CMAKE_CROSSCOMPILING OR EMSCRIPTEN)
    set(_raze_default_launchers OFF)
endif()
option(RAZE_BUILD_TEST_LAUNCHERS "Build tiny native CTest launcher targets for IDE Startup Item (e.g. Visual Studio)" ${_raze_default_launchers})

set(RAZE_QEMU_EXECUTABLE "" CACHE FILEPATH "Path to qemu-user executable (auto-detected when RAZE_USE_QEMU=ON)")
set(RAZE_QEMU_SYSROOT "${CMAKE_SYSROOT}" CACHE PATH "Target sysroot passed to QEMU via -L (ignored if RAZE_QEMU_STATIC=ON)")
set(RAZE_QEMU_COMMON_ARGS "" CACHE STRING "Extra common arguments passed to QEMU before per-ISA -cpu flags")
set(RAZE_TEST_ISAS "" CACHE STRING "Optional semicolon-separated allowlist of ISA config names to build and test")

if(EMSCRIPTEN OR CMAKE_SYSTEM_PROCESSOR MATCHES "^(wasm32|wasm64)$")
    set(_RAZE_TARGET_ARCH_FAMILY "wasm")
    set(_RAZE_DEFAULT_QEMU_NAMES "")
    set(_RAZE_DEFAULT_QEMU_CPU_ARGS "")
    set(_RAZE_DEFAULT_SYSROOT "")

    if(NOT DEFINED RAZE_TEST_ARCH_CONFIGS)
        set(RAZE_TEST_ARCH_CONFIGS
            "WASM_SIMD128|-msimd128| | | |default@ "
            "WASM_RELAXED_SIMD|-msimd128 -mrelaxed-simd| | | |default@ "
        )
    endif()

elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64|i[3-6]86|x86)$")
    set(_RAZE_TARGET_ARCH_FAMILY "x86")
    set(_RAZE_DEFAULT_QEMU_NAMES qemu-x86_64 qemu-x86_64-static)
    set(_RAZE_DEFAULT_QEMU_CPU_ARGS "-cpu max")
    set(_RAZE_DEFAULT_SYSROOT "")

    if(NOT DEFINED RAZE_TEST_ARCH_CONFIGS)
        set(RAZE_TEST_ARCH_CONFIGS
            "SSE2|-msse2| |RAZE_HAS_SSE2_SUPPORT=1|-tp=px|default@-cpu max"
            "SSE3|-msse3| |RAZE_HAS_SSE3_SUPPORT=1|-tp=px|default@-cpu max"
            "SSSE3|-mssse3| |RAZE_HAS_SSSE3_SUPPORT=1|-tp=px|default@-cpu max"
            "SSE41|-msse4.1| |RAZE_HAS_SSE41_SUPPORT=1|-tp=px|default@-cpu max"
            "SSE42|-msse4.2| |RAZE_HAS_SSE42_SUPPORT=1|-tp=px|default@-cpu max"
            "AVX|-mavx|/arch:AVX|RAZE_HAS_AVX_SUPPORT=1|-tp=sandybridge|default@-cpu max"
            "FMA3|-mfma -mavx|/arch:AVX|RAZE_HAS_FMA3_SUPPORT=1|-tp=haswell|default@-cpu max"
            "AVX2|-mavx2|/arch:AVX2|RAZE_HAS_AVX2_SUPPORT=1|-tp=haswell|default@-cpu max"
            "AVX2BMI2|-mavx2 -mbmi2 -mbmi|/arch:AVX2|RAZE_HAS_AVX2_SUPPORT=1|-tp=haswell|default@-cpu max"
            "AVX512F|-mavx512f|/arch:AVX2|RAZE_HAS_AVX512F_SUPPORT=1|-tp=skylake|default@-cpu max"
            "AVX512BW|-mavx512f -mavx512bw|/arch:AVX2|RAZE_HAS_AVX512BW_SUPPORT=1,RAZE_HAS_AVX512F_SUPPORT=1|-tp=skylake|default@-cpu max"
            "AVX512DQ|-mavx512f -mavx512dq|/arch:AVX2|RAZE_HAS_AVX512DQ_SUPPORT=1,RAZE_HAS_AVX512F_SUPPORT=1|-tp=skylake|default@-cpu max"
            "AVX512BWDQ|-mavx512f -mavx512bw -mavx512dq|/arch:AVX2|RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512BW_SUPPORT=1,RAZE_HAS_AVX512DQ_SUPPORT=1|-tp=skylake|default@-cpu max"
            "AVX512VLBWDQ|-mavx512f -mavx512vl -mavx512bw -mavx512dq|/arch:AVX2|RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512BW_SUPPORT=1,RAZE_HAS_AVX512DQ_SUPPORT=1,RAZE_HAS_AVX512VL_SUPPORT=1|-tp=skylake|default@-cpu max"
            "AVX512VLDQ|-mavx512f -mavx512vl -mavx512dq|/arch:AVX2|RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512DQ_SUPPORT=1,RAZE_HAS_AVX512VL_SUPPORT=1|-tp=skylake|default@-cpu max"
            "AVX512VLBW|-mavx512f -mavx512vl -mavx512bw|/arch:AVX2|RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512BW_SUPPORT=1,RAZE_HAS_AVX512VL_SUPPORT=1|-tp=skylake|default@-cpu max"
            "AVX512VLF|-mavx512f -mavx512vl|/arch:AVX2|RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512VL_SUPPORT=1|-tp=skylake|default@-cpu max"
            "AVX512VBMI|-mavx512f -mavx512vbmi -mavx512bw|/arch:AVX2|RAZE_HAS_AVX512VBMI_SUPPORT=1,RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512BW_SUPPORT=1|-tp=icelake|default@-cpu max"
            "AVX512VBMI2|-mavx512f -mavx512vbmi2 -mavx512vbmi -mavx512bw|/arch:AVX2|RAZE_HAS_AVX512VBMI2_SUPPORT=1,RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512BW_SUPPORT=1,RAZE_HAS_AVX512VBMI_SUPPORT=1|-tp=icelake|default@-cpu max"
            "AVX512VBMIVL|-mavx512f -mavx512vbmi -mavx512vl|/arch:AVX2|RAZE_HAS_AVX512VBMI_SUPPORT=1,RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512VL_SUPPORT=1,RAZE_HAS_AVX512BW_SUPPORT=1|-tp=icelake|default@-cpu max"
            "AVX512VBMI2VL|-mavx512f -mavx512vbmi2 -mavx512vbmi -mavx512vl|/arch:AVX2|RAZE_HAS_AVX512VBMI2_SUPPORT=1,RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512BW_SUPPORT=1,RAZE_HAS_AVX512VL_SUPPORT=1,RAZE_HAS_AVX512VBMI_SUPPORT=1|-tp=icelake|default@-cpu max"
            "AVX512VBMIDQ|-mavx512f -mavx512vbmi -mavx512bw -mavx512dq|/arch:AVX2|RAZE_HAS_AVX512VBMI_SUPPORT=1,RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512BW_SUPPORT=1,RAZE_HAS_AVX512DQ_SUPPORT=1|-tp=icelake|default@-cpu max"
            "AVX512VBMI2DQ|-mavx512f -mavx512vbmi2 -mavx512vbmi -mavx512bw -mavx512dq|/arch:AVX2|RAZE_HAS_AVX512VBMI2_SUPPORT=1,RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512BW_SUPPORT=1,RAZE_HAS_AVX512DQ_SUPPORT=1,RAZE_HAS_AVX512VBMI_SUPPORT=1|-tp=icelake|default@-cpu max"
            "AVX512VBMIVLDQ|-mavx512f -mavx512vbmi -mavx512bw -mavx512dq -mavx512vl|/arch:AVX2|RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512BW_SUPPORT=1,RAZE_HAS_AVX512DQ_SUPPORT=1,RAZE_HAS_AVX512VL_SUPPORT=1,RAZE_HAS_AVX512VBMI_SUPPORT=1|-tp=icelake|default@-cpu max"
            "AVX512VBMI2VLDQ|-mavx512f -mavx512vbmi2 -mavx512vbmi -mavx512bw -mavx512dq -mavx512vl|/arch:AVX2|RAZE_HAS_AVX512F_SUPPORT=1,RAZE_HAS_AVX512BW_SUPPORT=1,RAZE_HAS_AVX512DQ_SUPPORT=1,RAZE_HAS_AVX512VL_SUPPORT=1,RAZE_HAS_AVX512VBMI_SUPPORT=1,RAZE_HAS_AVX512VBMI2_SUPPORT=1|-tp=icelake|default@-cpu max"
        )
    endif()

elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|AARCH64|arm64|ARM64)$")
    set(_RAZE_TARGET_ARCH_FAMILY "aarch64")
    set(_RAZE_DEFAULT_QEMU_NAMES qemu-aarch64 qemu-aarch64-static)
    set(_RAZE_DEFAULT_QEMU_CPU_ARGS "-cpu max")
    set(_RAZE_DEFAULT_SYSROOT "/usr/aarch64-linux-gnu")

    if(NOT DEFINED RAZE_TEST_ARCH_CONFIGS)
        set(RAZE_TEST_ARCH_CONFIGS
            "ASIMD|-march=armv8-a| | | |default@-cpu max,sve=off"
            "ASIMD_DOT|-march=armv8.2-a+dotprod+fp16| | | |default@-cpu max,sve=off"
            "SVE|-march=armv8-a+sve| | | |vl128@-cpu max,sve-default-vector-length=16::vl256@-cpu max,sve-default-vector-length=32::vl512@-cpu max,sve-default-vector-length=64"
            "SVE2|-march=armv9-a| | | |vl128@-cpu max,sve-default-vector-length=16::vl256@-cpu max,sve-default-vector-length=32::vl512@-cpu max,sve-default-vector-length=64"
        )
    endif()

elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^riscv64$")
    set(_RAZE_TARGET_ARCH_FAMILY "riscv64")
    set(_RAZE_DEFAULT_QEMU_NAMES qemu-riscv64 qemu-riscv64-static)
    set(_RAZE_DEFAULT_QEMU_CPU_ARGS "-cpu rv64,v=true,vlen=256,elen=64")
    set(_RAZE_DEFAULT_SYSROOT "/usr/riscv64-linux-gnu")

    if(NOT DEFINED RAZE_TEST_ARCH_CONFIGS)
        set(RAZE_TEST_ARCH_CONFIGS
            "RVV10|-march=rv64gcv| | | |vlen128@-cpu rv64,v=true,vlen=128,elen=64::vlen256@-cpu rv64,v=true,vlen=256,elen=64::vlen512@-cpu rv64,v=true,vlen=512,elen=64"
            "RVV10_B|-march=rv64gcv_zba_zbb| | | |vlen128@-cpu rv64,v=true,zba=true,zbb=true,vlen=128,elen=64::vlen256@-cpu rv64,v=true,zba=true,zbb=true,vlen=256,elen=64::vlen512@-cpu rv64,v=true,zba=true,zbb=true,vlen=512,elen=64"
            "RVV10_VLEN128|-march=rv64gcv_zvl128b -mrvv-vector-bits=zvl| | | |vlen128@-cpu rv64,v=true,vlen=128,elen=64"
            "RVV10_VLEN256|-march=rv64gcv_zvl256b -mrvv-vector-bits=zvl| | | |vlen256@-cpu rv64,v=true,vlen=256,elen=64"
            "RVV10_VLEN512|-march=rv64gcv_zvl512b -mrvv-vector-bits=zvl| | | |vlen512@-cpu rv64,v=true,vlen=512,elen=64"
        )
    endif()

elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^(ppc64le|powerpc64le)$")
    set(_RAZE_TARGET_ARCH_FAMILY "ppc64le")
    set(_RAZE_DEFAULT_QEMU_NAMES qemu-ppc64le qemu-ppc64le-static)
    set(_RAZE_DEFAULT_QEMU_CPU_ARGS "-cpu power10")
    set(_RAZE_DEFAULT_SYSROOT "/usr/powerpc64le-linux-gnu")

    if(NOT DEFINED RAZE_TEST_ARCH_CONFIGS)
        set(RAZE_TEST_ARCH_CONFIGS
            "POWER8|-mcpu=power8 -mvsx| | | |default@-cpu power8"
            "POWER9|-mcpu=power9 -mvsx| | | |default@-cpu power9"
            "POWER10|-mcpu=power10 -mvsx| | | |default@-cpu power10"
        )
    endif()

else()
    set(_RAZE_TARGET_ARCH_FAMILY "generic")
    set(_RAZE_DEFAULT_QEMU_NAMES "")
    set(_RAZE_DEFAULT_QEMU_CPU_ARGS "")
    set(_RAZE_DEFAULT_SYSROOT "")
    if(NOT DEFINED RAZE_TEST_ARCH_CONFIGS)
        set(RAZE_TEST_ARCH_CONFIGS "DEFAULT| | | | |default@ ")
    endif()
endif()

set(_RAZE_QEMU_CMD_PREFIX "")
set(_RAZE_WASM_RUNNER_CMD "")

if(EMSCRIPTEN)
    if(CMAKE_CROSSCOMPILING_EMULATOR)
        set(_RAZE_WASM_RUNNER_CMD ${CMAKE_CROSSCOMPILING_EMULATOR})
    else()
        find_program(RAZE_NODE_EXECUTABLE NAMES node nodejs)
        if(RAZE_NODE_EXECUTABLE)
            set(_RAZE_WASM_RUNNER_CMD "${RAZE_NODE_EXECUTABLE}")
        endif()
    endif()
endif()

if(RAZE_USE_QEMU OR RAZE_QEMU_EXECUTABLE)
    if(NOT RAZE_QEMU_EXECUTABLE AND _RAZE_DEFAULT_QEMU_NAMES)
        find_program(_raze_found_qemu NAMES ${_RAZE_DEFAULT_QEMU_NAMES})
        if(_raze_found_qemu)
            set(RAZE_QEMU_EXECUTABLE "${_raze_found_qemu}" CACHE FILEPATH "" FORCE)
        else()
            message(FATAL_ERROR
                "RAZE_USE_QEMU is ON for '${CMAKE_SYSTEM_PROCESSOR}', but none of "
                "[${_RAZE_DEFAULT_QEMU_NAMES}] were found. Set RAZE_QEMU_EXECUTABLE explicitly."
            )
        endif()
    endif()

    if(RAZE_QEMU_EXECUTABLE)
        list(APPEND _RAZE_QEMU_CMD_PREFIX "${RAZE_QEMU_EXECUTABLE}")

        if(NOT RAZE_QEMU_STATIC)
            set(_effective_sysroot "${RAZE_QEMU_SYSROOT}")
            if(NOT _effective_sysroot AND _RAZE_DEFAULT_SYSROOT AND EXISTS "${_RAZE_DEFAULT_SYSROOT}")
                set(_effective_sysroot "${_RAZE_DEFAULT_SYSROOT}")
            endif()
            if(_effective_sysroot)
                list(APPEND _RAZE_QEMU_CMD_PREFIX -L "${_effective_sysroot}")
            endif()
        endif()

        if(RAZE_QEMU_COMMON_ARGS)
            if(RAZE_QEMU_COMMON_ARGS MATCHES ";")
                list(APPEND _RAZE_QEMU_CMD_PREFIX ${RAZE_QEMU_COMMON_ARGS})
            else()
                separate_arguments(_raze_qemu_common_parsed UNIX_COMMAND "${RAZE_QEMU_COMMON_ARGS}")
                list(APPEND _RAZE_QEMU_CMD_PREFIX ${_raze_qemu_common_parsed})
            endif()
        endif()

        message(STATUS "RAZE QEMU runner: ${_RAZE_QEMU_CMD_PREFIX}")
    endif()
endif()

set(_RAZE_ACTIVE_TEST_ARCH_CONFIGS "")

set(_raze_saved_try_compile_type "${CMAKE_TRY_COMPILE_TARGET_TYPE}")
if(CMAKE_CROSSCOMPILING)
    set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
endif()

foreach(_arch_config IN LISTS RAZE_TEST_ARCH_CONFIGS)
    string(REPLACE "|" ";" _cfg "${_arch_config}")
    list(GET _cfg 0 _arch_name)
    list(GET _cfg 1 _arch_gcc_flags)
    string(STRIP "${_arch_gcc_flags}" _arch_gcc_flags)

    if(RAZE_TEST_ISAS AND NOT (_arch_name IN_LIST RAZE_TEST_ISAS))
        continue()
    endif()

    if(NOT _RAZE_TARGET_ARCH_FAMILY STREQUAL "x86"
       AND NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC"
       AND _arch_gcc_flags)
        string(REGEX REPLACE "[^A-Za-z0-9_]" "_" _flag_var "RAZE_CXX_FLAG_${_arch_name}")
        check_cxx_compiler_flag("${_arch_gcc_flags}" ${_flag_var})
        if(NOT ${${_flag_var}})
            message(STATUS "RAZE: compiler does not support '${_arch_gcc_flags}'; skipping ${_arch_name} tests")
            continue()
        endif()
    endif()

    list(APPEND _RAZE_ACTIVE_TEST_ARCH_CONFIGS "${_arch_config}")
endforeach()

if(_raze_saved_try_compile_type)
    set(CMAKE_TRY_COMPILE_TARGET_TYPE "${_raze_saved_try_compile_type}")
else()
    unset(CMAKE_TRY_COMPILE_TARGET_TYPE)
endif()

function(raze_set_cxx23 target)
    if("cxx_std_23" IN_LIST CMAKE_CXX_COMPILE_FEATURES)
        set_target_properties(${target} PROPERTIES
            CXX_STANDARD 23
            CXX_STANDARD_REQUIRED ON
            CXX_EXTENSIONS OFF
            CXX_SCAN_FOR_MODULES OFF
        )
        target_compile_features(${target} PRIVATE cxx_std_23)
    else()
        set_target_properties(${target} PROPERTIES
            CXX_EXTENSIONS OFF
            CXX_SCAN_FOR_MODULES OFF
        )
        target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-std=c++23>)
    endif()
endfunction()

function(raze_add_parent_target target)
    string(REGEX REPLACE "[^.]+\\.([^.]+)$" "\\1" parent_target ${target})
    string(REGEX REPLACE "^.*\\.([^.]+)$" "\\1" suffix ${parent_target})

    if(NOT TARGET ${target})
        add_custom_target(${target})
        set_property(TARGET ${target} PROPERTY FOLDER "${suffix}")
    endif()

    if(NOT ${parent_target} STREQUAL ${target})
        raze_add_parent_target(${parent_target})
        add_dependencies(${parent_target} ${target})
    endif()
endfunction()

function(_raze_register_ctest_runs test_base arch_name isa_target qemu_runs_spec)
    string(STRIP "${qemu_runs_spec}" qemu_runs_spec)

    if(_RAZE_QEMU_CMD_PREFIX AND qemu_runs_spec)
        string(REPLACE "::" ";" _runs_list "${qemu_runs_spec}")
        list(LENGTH _runs_list _runs_count)

        foreach(_run_entry IN LISTS _runs_list)
            string(FIND "${_run_entry}" "@" _at_pos)
            if(_at_pos EQUAL -1)
                set(_run_suffix "default")
                set(_run_args_str "${_run_entry}")
            else()
                string(SUBSTRING "${_run_entry}" 0 ${_at_pos} _run_suffix)
                math(EXPR _args_start "${_at_pos} + 1")
                string(SUBSTRING "${_run_entry}" ${_args_start} -1 _run_args_str)
            endif()

            string(STRIP "${_run_suffix}" _run_suffix)
            string(STRIP "${_run_args_str}" _run_args_str)

            set(_run_args_list "")
            if(_run_args_str)
                separate_arguments(_run_args_list UNIX_COMMAND "${_run_args_str}")
            endif()

            if(_runs_count EQUAL 1 AND _run_suffix STREQUAL "default")
                set(_ctest_name "${test_base}.${arch_name}")
                set(_ctest_labels "${test_base};${arch_name}")
            else()
                set(_ctest_name "${test_base}.${arch_name}.${_run_suffix}")
                set(_ctest_labels "${test_base};${arch_name};${arch_name}.${_run_suffix}")
            endif()

            add_test(
                NAME "${_ctest_name}"
                COMMAND ${_RAZE_QEMU_CMD_PREFIX}
                        ${_run_args_list}
                        "$<TARGET_FILE:${isa_target}>"
                WORKING_DIRECTORY "$<TARGET_FILE_DIR:${isa_target}>"
            )
            set_tests_properties("${_ctest_name}" PROPERTIES LABELS "${_ctest_labels}")
        endforeach()
    elseif(_RAZE_QEMU_CMD_PREFIX)
        set(_default_cpu_list "")
        if(_RAZE_DEFAULT_QEMU_CPU_ARGS)
            separate_arguments(_default_cpu_list UNIX_COMMAND "${_RAZE_DEFAULT_QEMU_CPU_ARGS}")
        endif()

        set(_ctest_name "${test_base}.${arch_name}")
        add_test(
            NAME "${_ctest_name}"
            COMMAND ${_RAZE_QEMU_CMD_PREFIX}
                    ${_default_cpu_list}
                    "$<TARGET_FILE:${isa_target}>"
            WORKING_DIRECTORY "$<TARGET_FILE_DIR:${isa_target}>"
        )
        set_tests_properties("${_ctest_name}" PROPERTIES LABELS "${test_base};${arch_name}")
    elseif(EMSCRIPTEN AND _RAZE_WASM_RUNNER_CMD)
        set(_ctest_name "${test_base}.${arch_name}")
        add_test(
            NAME "${_ctest_name}"
            COMMAND ${_RAZE_WASM_RUNNER_CMD} "$<TARGET_FILE:${isa_target}>"
            WORKING_DIRECTORY "$<TARGET_FILE_DIR:${isa_target}>"
        )
        set_tests_properties("${_ctest_name}" PROPERTIES LABELS "${test_base};${arch_name}")
    else()
        set(_ctest_name "${test_base}.${arch_name}")
        add_test(
            NAME "${_ctest_name}"
            COMMAND ${isa_target}
            WORKING_DIRECTORY "$<TARGET_FILE_DIR:${isa_target}>"
        )
        set_tests_properties("${_ctest_name}" PROPERTIES LABELS "${test_base};${arch_name}")
    endif()
endfunction()

function(raze_generate_test root main_source rootpath file)
    if(ARGC GREATER 4)
        set(parent_target ${ARGV4})
    else()
        set(parent_target "unit")
    endif()

    string(REPLACE ".cpp" "" base ${file})
    string(REPLACE "/" "." base ${base})
    string(REPLACE "\\" "." base ${base})

    if(NOT root STREQUAL "")
        set(test "${root}.${base}")
    else()
        set(test "${base}")
    endif()

    if(NOT EXISTS "${main_source}")
        message(FATAL_ERROR
            "raze_generate_test: main.cpp not found: ${main_source}"
        )
    endif()

    set(main_target "${test}.main")

    add_library(${main_target} OBJECT "${main_source}")

    set_target_properties(${main_target} PROPERTIES
        EXCLUDE_FROM_DEFAULT_BUILD TRUE
        EXCLUDE_FROM_ALL TRUE
    )

    raze_set_cxx23(${main_target})

    target_include_directories(${main_target} PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/include
    )
    target_link_libraries(${main_target} PRIVATE raze::raze)

    if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        target_compile_options(${main_target} PRIVATE
            /bigobj
            /permissive-
            /MP
        )
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        target_compile_options(${main_target} PRIVATE
            -Wall -Wextra -Wshadow -fdiagnostics-color=always
            -Wno-attributes
            -Wno-ignored-attributes
            -Wno-unused-parameter
            -Wno-unused-variable
            -Wno-unused-but-set-variable
            -Wno-unused-function
            -Wno-unused-local-typedefs
            -Wno-unknown-pragmas
            -Wno-psabi
        )
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "NVHPC")
        target_compile_options(${main_target} PRIVATE
            -noswitcherror
        )
    else()
        target_compile_options(${main_target} PRIVATE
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

    set(isa_targets "")

    foreach(arch_config IN LISTS _RAZE_ACTIVE_TEST_ARCH_CONFIGS)
        string(REPLACE "|" ";" config_list "${arch_config}")

        list(GET config_list 0 arch_name)
        list(GET config_list 1 gcc_and_llvm_flags)
        list(GET config_list 2 msvc_arch_flag)
        list(GET config_list 3 msvc_defs)
        list(GET config_list 4 nvhpc_tp_flag)
        list(LENGTH config_list _cfg_len)
        if(_cfg_len GREATER 5)
            list(GET config_list 5 qemu_runs_spec)
        else()
            set(qemu_runs_spec "")
        endif()

        string(STRIP "${gcc_and_llvm_flags}" gcc_and_llvm_flags)
        string(STRIP "${msvc_arch_flag}" msvc_arch_flag)
        string(STRIP "${msvc_defs}" msvc_defs)
        string(STRIP "${nvhpc_tp_flag}" nvhpc_tp_flag)

        set(isa_target "${test}.${arch_name}")

        add_executable(
            ${isa_target}
            "${rootpath}${file}"
        )

        target_sources(
            ${isa_target}
            PRIVATE
                $<TARGET_OBJECTS:${main_target}>
        )

        set_target_properties(${isa_target} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/unit"
            EXCLUDE_FROM_DEFAULT_BUILD TRUE
            EXCLUDE_FROM_ALL TRUE
            OUTPUT_NAME "${test}.${arch_name}"
        )

        raze_set_cxx23(${isa_target})

        target_include_directories(
            ${isa_target}
            PRIVATE
                ${CMAKE_SOURCE_DIR}
                ${CMAKE_SOURCE_DIR}/include
        )

        target_compile_definitions(
            ${isa_target}
            PRIVATE
                RAZE_TEST_ARCH_NAMESPACE=raze_test_${arch_name}
        )

        if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
            if(msvc_defs)
                string(REPLACE "," ";" msvc_defs_list "${msvc_defs}")
                target_compile_definitions(${isa_target} PRIVATE ${msvc_defs_list})
            endif()

            target_compile_options(${isa_target} PRIVATE
                /bigobj
                /permissive-
                /Od
                /MP
                $<$<BOOL:${msvc_arch_flag}>:${msvc_arch_flag}>
            )
        elseif(CMAKE_CXX_COMPILER_ID STREQUAL "NVHPC")
            set(flags_list "")
            if(gcc_and_llvm_flags)
                separate_arguments(flags_list UNIX_COMMAND "${gcc_and_llvm_flags}")
            endif()

            target_compile_options(${isa_target} PRIVATE
                $<$<BOOL:${nvhpc_tp_flag}>:${nvhpc_tp_flag}>
                ${flags_list}
                -noswitcherror
                $<$<CONFIG:Debug>:-g>
            )
        else()
            set(flags_list "")
            if(gcc_and_llvm_flags)
                separate_arguments(flags_list UNIX_COMMAND "${gcc_and_llvm_flags}")
            endif()

            target_compile_options(${isa_target} PRIVATE
                ${flags_list}
                $<$<CONFIG:Debug>:-g>
                -Wno-psabi
            )

            if(EMSCRIPTEN)
                target_link_options(${isa_target} PRIVATE
                    ${flags_list}
                    -sALLOW_MEMORY_GROWTH=1
                    -sSTACK_SIZE=1048576
                )
            endif()

            if(RAZE_QEMU_STATIC AND _RAZE_QEMU_CMD_PREFIX)
                target_link_options(${isa_target} PRIVATE -static)
            endif()
        endif()

        target_link_libraries(${isa_target} PRIVATE raze::raze)

        _raze_register_ctest_runs("${test}" "${arch_name}" "${isa_target}" "${qemu_runs_spec}")

        list(APPEND isa_targets ${isa_target})
    endforeach()

    if(RAZE_BUILD_TEST_LAUNCHERS AND NOT CMAKE_CROSSCOMPILING)
        set(_launcher_source "${CMAKE_CURRENT_BINARY_DIR}/${test}.ctest_launcher.cpp")
        string(REPLACE "." "\\." _test_label_regex "${test}")

        get_property(_is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
        if(_is_multi_config)
            set(_ctest_cfg_flag " -C $<CONFIG>")
        else()
            set(_ctest_cfg_flag "")
        endif()

        if(WIN32)
            file(TO_NATIVE_PATH "${CMAKE_CTEST_COMMAND}" _raze_ctest_native)
            file(TO_NATIVE_PATH "${CMAKE_BINARY_DIR}" _raze_binary_dir_native)
            set(_ctest_cmd "\"\"${_raze_ctest_native}\" --test-dir \"${_raze_binary_dir_native}\"${_ctest_cfg_flag} --output-on-failure --parallel -L \"^${_test_label_regex}$\"\"")
        else()
            set(_ctest_cmd "'${CMAKE_CTEST_COMMAND}' --test-dir '${CMAKE_BINARY_DIR}'${_ctest_cfg_flag} --output-on-failure --parallel -L '^${_test_label_regex}$'")
        endif()

        file(GENERATE
            OUTPUT "${_launcher_source}"
            CONTENT "#include <cstdlib>\n#ifndef _WIN32\n#include <sys/wait.h>\n#endif\nint main() {\n    const int rc = std::system(R\"raze_cmd(${_ctest_cmd})raze_cmd\");\n#ifdef _WIN32\n    return rc;\n#else\n    return (rc != -1 && WIFEXITED(rc)) ? WEXITSTATUS(rc) : 1;\n#endif\n}\n"
        )

        add_executable(${test} "${_launcher_source}")
        set_target_properties(${test} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/unit"
            OUTPUT_NAME "${test}"
            FOLDER "Tests"
            CXX_SCAN_FOR_MODULES OFF
        )
        add_dependencies(${test} ${isa_targets})
    else()
        add_custom_target(${test} ALL DEPENDS ${isa_targets})
        set_target_properties(${test} PROPERTIES FOLDER "Tests")
    endif()

    if(NOT TARGET ${parent_target})
        add_custom_target(${parent_target})
    endif()

    add_dependencies(${parent_target} ${test})
    raze_add_parent_target(${test})
endfunction()

function(raze_glob_unit root relative pattern)
    if(ARGC GREATER 3)
        set(parent_target ${ARGV3})
    else()
        set(parent_target "unit")
    endif()

    set(main_source "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")

    file(GLOB files
        CONFIGURE_DEPENDS
        RELATIVE ${relative}
        ${pattern}
    )

    foreach(file ${files})
        raze_generate_test(
            "${root}"
            "${main_source}"
            "${relative}/"
            ${file}
            ${parent_target}
        )
    endforeach()
endfunction()

function(raze_make_unit root)
    if(ARGC GREATER 1 AND NOT ARGV1 MATCHES "\\.(cpp|h)$")
        set(parent_target ${ARGV1})
        set(start_idx 2)
    else()
        set(parent_target "unit")
        set(start_idx 1)
    endif()

    set(main_source "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")

    foreach(i RANGE ${start_idx} ${ARGC})
        if(i LESS ARGC)
            list(GET ARGV ${i} file)

            raze_generate_test(
                ${root}
                "${main_source}"
                "${CMAKE_CURRENT_SOURCE_DIR}/"
                ${file}
                ${parent_target}
            )
        endif()
    endforeach()
endfunction()

function(raze_configure_test_target target)
    raze_set_cxx23(${target})

    target_include_directories(${target} PRIVATE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/include)
    target_link_libraries(${target} PRIVATE raze::raze)

    if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        target_compile_options(${target} PRIVATE /bigobj /permissive- /Od /MP)
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "NVHPC")
        target_compile_options(${target} PRIVATE -noswitcherror)
    endif()

    if(EMSCRIPTEN)
        target_link_options(${target} PRIVATE -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=1048576)
    endif()

    if(RAZE_QEMU_STATIC AND _RAZE_QEMU_CMD_PREFIX AND NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        target_link_options(${target} PRIVATE -static)
    endif()
endfunction()

function(raze_configure_default_arch_test_target target)
    raze_configure_test_target(${target})

    if(_RAZE_TARGET_ARCH_FAMILY STREQUAL "riscv64" AND NOT CMAKE_CXX_FLAGS MATCHES "-march=")
        target_compile_options(${target} PRIVATE -march=rv64gcv)
    elseif(EMSCRIPTEN AND NOT CMAKE_CXX_FLAGS MATCHES "-msimd128")
        target_compile_options(${target} PRIVATE -msimd128)
        target_link_options(${target} PRIVATE -msimd128)
    endif()

    target_compile_definitions(
        ${target}
        PRIVATE
            RAZE_TEST_ARCH_NAMESPACE=raze_test_default_arch
    )
endfunction()

function(raze_generate_default_arch_test root main_source rootpath file)
    if(ARGC GREATER 4)
        set(parent_target ${ARGV4})
    else()
        set(parent_target "unit")
    endif()

    string(REPLACE ".cpp" "" base "${file}")
    string(REPLACE "/" "." base "${base}")
    string(REPLACE "\\" "." base "${base}")

    if(NOT root STREQUAL "")
        set(test "${root}.${base}")
    else()
        set(test "${base}")
    endif()

    if(NOT EXISTS "${main_source}")
        message(FATAL_ERROR
            "raze_generate_default_arch_test: main.cpp not found: ${main_source}"
        )
    endif()

    add_executable(
        ${test}
        "${main_source}"
        "${rootpath}${file}"
    )

    set_target_properties(${test} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/unit"
        OUTPUT_NAME "${test}"
        FOLDER "Tests"
    )

    raze_configure_default_arch_test_target(${test})

    if(_RAZE_QEMU_CMD_PREFIX)
        set(_default_cpu_list "")
        if(_RAZE_DEFAULT_QEMU_CPU_ARGS)
            separate_arguments(_default_cpu_list UNIX_COMMAND "${_RAZE_DEFAULT_QEMU_CPU_ARGS}")
        endif()

        add_test(
            NAME ${test}
            COMMAND ${_RAZE_QEMU_CMD_PREFIX}
                    ${_default_cpu_list}
                    "$<TARGET_FILE:${test}>"
            WORKING_DIRECTORY "$<TARGET_FILE_DIR:${test}>"
        )
    elseif(EMSCRIPTEN AND _RAZE_WASM_RUNNER_CMD)
        add_test(
            NAME ${test}
            COMMAND ${_RAZE_WASM_RUNNER_CMD} "$<TARGET_FILE:${test}>"
            WORKING_DIRECTORY "$<TARGET_FILE_DIR:${test}>"
        )
    else()
        add_test(
            NAME ${test}
            COMMAND ${test}
            WORKING_DIRECTORY "$<TARGET_FILE_DIR:${test}>"
        )
    endif()

    set_tests_properties(${test} PROPERTIES LABELS "${test};default_arch")

    raze_add_parent_target(${test})

    if(NOT TARGET ${parent_target})
        add_custom_target(${parent_target})
    endif()

    add_dependencies(${parent_target} ${test})
endfunction()

function(raze_glob_default_arch_unit root relative pattern)
    if(ARGC GREATER 3)
        set(parent_target ${ARGV3})
    else()
        set(parent_target "unit")
    endif()

    set(main_source "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")

    file(
        GLOB files
        CONFIGURE_DEPENDS
        RELATIVE "${relative}"
        "${relative}/${pattern}"
    )

    foreach(file IN LISTS files)
        if(file STREQUAL "main.cpp")
            continue()
        endif()

        raze_generate_default_arch_test(
            "${root}"
            "${main_source}"
            "${relative}/"
            "${file}"
            "${parent_target}"
        )
    endforeach()
endfunction()