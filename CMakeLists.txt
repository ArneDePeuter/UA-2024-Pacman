cmake_minimum_required(VERSION 3.26)
project(pacman)

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/pacmanSfmlLibrary)

add_executable(pacman main.cpp)

target_link_libraries(pacman PRIVATE pacmanSfmlLibrary)
