cmake_minimum_required(VERSION 3.31)

project(2048 VERSION 1.0)

set(CMAKE_C_STANDARD_REQUIRED 17)
set(CMAKE_CXX_STANDARD_REQUIRED 17)
set(BUILD_RAYLIB_CPP_MODULES ON)

add_subdirectory(raylib)

include_directories(raylib-cpp/include)

file(GLOB_RECURSE CPP_SRC_FILES src/*.cpp)
add_executable (${CMAKE_PROJECT_NAME} ${CPP_SRC_FILES})

target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE -Wall -O3)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE raylib)
