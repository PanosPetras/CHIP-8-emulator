cmake_minimum_required(VERSION 3.15)
project(CHIP-8 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL2 REQUIRED)
find_package(nlohmann_json REQUIRED)

include_directories(${PROJECT_SOURCE_DIR}/include)
file(GLOB_RECURSE SOURCES "${PROJECT_SOURCE_DIR}/source/*.cpp")
file(GLOB_RECURSE HEADERS "${PROJECT_SOURCE_DIR}/include/*.h")

add_executable(chip8 ${SOURCES} ${HEADERS})
target_link_libraries(chip8 PRIVATE SDL2::SDL2 nlohmann_json::nlohmann_json)
target_compile_options(chip8 PRIVATE -Wall -Wextra -Wpedantic)