cmake_minimum_required(VERSION 3.26)
project(pacmanSfmlLibrary)

set(CMAKE_CXX_STANDARD 17)

cmake_minimum_required(VERSION 3.26)
project(pacmanSfmlLibrary)

set(CMAKE_CXX_STANDARD 17)

set(PACMAN_LOGIC_BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR}/pacmanLogicLibrary)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../pacmanLogicLibrary ${PACMAN_LOGIC_BINARY_DIR})

set(SFML_SRC
        src/Game.cpp
)

add_library(pacmanSfmlLibrary ${SFML_SRC})
target_link_libraries(pacmanSfmlLibrary PRIVATE pacmanLogicLibrary)

