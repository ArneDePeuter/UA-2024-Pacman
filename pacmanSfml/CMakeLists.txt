cmake_minimum_required(VERSION 3.26)
project(pacmanSfml)

set(CMAKE_CXX_STANDARD 17)

# SFML SETUP
IF(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    SET (CMAKE_INSTALL_PREFIX "${CMAKE_BINARY_DIR}/installed" CACHE PATH "default install path" FORCE)
ENDIF()
INCLUDE_DIRECTORIES(${SFML_INCLUDE_DIR})
FIND_PACKAGE(SFML 2 COMPONENTS system window graphics)

# Logic library SETUP
set(PACMAN_LOGIC_BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR}/pacmanLogicLibrary)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../pacmanLogicLibrary ${PACMAN_LOGIC_BINARY_DIR})

set(SRC
        src/GameWindow.cpp
        src/state/State.cpp
        src/state/StateManager.cpp
        src/Button.cpp
        src/factory/SFMLFactory.cpp
        src/factory/StateFactory.cpp
        src/Stopwatch.cpp
        src/exc/PacmanSfmlException.h
        src/exc/FactoryException.h
)

add_executable(pacmanSfml ${SRC} main.cpp)
target_link_libraries(pacmanSfml sfml-system sfml-graphics sfml-window pacmanLogicLibrary)

