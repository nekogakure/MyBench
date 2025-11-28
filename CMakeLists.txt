cmake_minimum_required(VERSION 4.0)
project(MyBench)

set(CMAKE_CXX_STANDARD 20)

add_executable(MyBench
        src/main.cpp
        src/benchmark/bench_cpu.cpp
        src/benchmark/bench_utils.cpp
        src/benchmark/report.cpp
)
