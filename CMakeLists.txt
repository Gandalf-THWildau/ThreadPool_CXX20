cmake_minimum_required(VERSION 3.10.0)
project(ThreadPool VERSION 0.1.0 LANGUAGES C CXX)

add_library(ThreadPool src/ThreadPool.cpp)

target_include_directories(ThreadPool PUBLIC include)

add_executable(test_app test/main.cpp)
target_link_libraries(test_app PRIVATE ThreadPool)

include(CTest)
enable_testing()

