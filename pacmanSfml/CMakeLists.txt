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
find_library(pacmanLogic pacmanLogic HINTS ${CMAKE_INSTALL_PREFIX}/lib)
include_directories(${CMAKE_INSTALL_PREFIX}/include/pacmanLogic)
if(NOT pacmanLogic)
    message(FATAL_ERROR "pacmanLogic library not found.")
endif()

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
    src/state/PlayingState.cpp
    src/view/PacmanView.cpp
    src/singleton/Mp3.cpp
    src/singleton/Camera.cpp
        src/view/SpriteView.cpp
        src/view/LevelView.cpp
        src/view/View.cpp
)

add_executable(pacmanSfml ${SRC} main.cpp)
target_link_libraries(pacmanSfml sfml-system sfml-graphics sfml-window ${pacmanLogic})
