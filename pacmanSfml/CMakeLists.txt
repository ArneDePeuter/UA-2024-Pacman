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
    src/Game.cpp
        src/Stopwatch.cpp
    src/exc/PacmanSfmlException.h
        src/exc/SpriteFactoryException.h
        src/draw/PacmanView.cpp
    src/singleton/Mp3.cpp
        src/draw/Camera.cpp
        src/draw/LevelViewManager.cpp
        src/draw/DrawAble.cpp
        src/Game.cpp
        src/singleton/SFMLContainer.cpp
        src/draw/View.cpp
        src/draw/PathNodeView.cpp
        src/draw/GhostView.cpp
        src/draw/ConsumableView.cpp
        src/exc/SFMLOpenError.h
        src/draw/Animator.cpp
        src/state/State.cpp
        src/state/MenuState.cpp
        src/state/MainMenu.cpp
        src/state/StateManager.cpp
        src/state/PlayingState.cpp
        src/state/GameEnd.cpp
        src/draw2/ModelView.cpp
        src/draw2/PacmanView.cpp
        src/draw2/EntityView.cpp
        src/draw2/Camera.cpp
        src/draw2/Animator.cpp
        src/draw2/GhostView.cpp
)

add_executable(pacmanSfml ${SRC} main.cpp)
target_link_libraries(pacmanSfml sfml-system sfml-graphics sfml-window ${pacmanLogic})
