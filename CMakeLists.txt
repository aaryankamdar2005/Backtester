cmake_minimum_required(VERSION 3.20)
project(HFTBacktester VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable Link Time Optimization (LTO)
include(CheckIPOSupported)
check_ipo_supported(RESULT result OUTPUT output)

# Offline CSV to Binary Converter
add_executable(csv_to_bin src/csv_to_bin.cpp)
if(result)
    set_property(TARGET csv_to_bin PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
endif()

# Core Backtest Engine
add_executable(backtest_engine src/main.cpp)
if(result)
    set_property(TARGET backtest_engine PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
endif()

# Strict compiler flags for performance
if(MSVC)
    # /O2: Maximize speed
    # /Oi: Generate intrinsic functions
    # /Ot: Favor fast code
    # /EHs-c-: Disable C++ exceptions
    # /GR-: Disable RTTI
    target_compile_options(backtest_engine PRIVATE 
        /O2 /Oi /Ot /EHs-c- /GR-
    )
    target_compile_options(csv_to_bin PRIVATE /O2)
else()
    # -O3: Maximize optimization
    # -march=native: Target specific CPU architecture for optimal SIMD
    # -fno-exceptions: Strip exception handling overhead
    # -fno-rtti: Strip RTTI overhead
    target_compile_options(backtest_engine PRIVATE 
        -O3 -march=native -fno-exceptions -fno-rtti
    )
    target_compile_options(csv_to_bin PRIVATE -O3)
endif()
