cmake_minimum_required(VERSION 3.10)
project(MatchingEngine VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Tell CMake where the header files are
include_directories(include)

# Compile the Generator
add_executable(generate_data src/generate_data.cpp)

# Compile the Main Engine
add_executable(engine src/main.cpp src/OrderBook.cpp)

# Google test setup
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# This prevents Windows from getting confused about compiler settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Compile the Test Runner
add_executable(run_tests tests/unit_tests.cpp src/OrderBook.cpp)

# Link GTest to Test Runner
target_link_libraries(run_tests gtest_main)
