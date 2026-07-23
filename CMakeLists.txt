cmake_minimum_required(VERSION 3.20)
project(tp_sso CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
  googlebenchmark
  URL https://github.com/google/benchmark/archive/refs/tags/v1.8.3.zip
)
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest googlebenchmark)

# tp::string library
add_library(tp_string src/tp_string.cpp)
target_include_directories(tp_string PUBLIC src)

# Tests
add_executable(test_tp_string tests/test_tp_string.cpp)
target_link_libraries(test_tp_string PRIVATE tp_string gtest_main)

# Benchmarks
add_executable(bench_string benchmarks/bench_string.cpp)
target_link_libraries(bench_string PRIVATE tp_string benchmark::benchmark benchmark::benchmark_main)
