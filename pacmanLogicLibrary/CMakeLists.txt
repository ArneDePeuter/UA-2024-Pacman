cmake_minimum_required(VERSION 3.26)
project(pacmanLogicLibrary)

set(CMAKE_CXX_STANDARD 17)

set(SRC
        #datastruct
        src/datastruct/Pos.cpp
        #enum
        src/enum/Direction.cpp
        src/enum/GhostState.h
        src/enum/MapType.h
        #exc
        src/exc/FileError.h
        src/exc/PacmanException.h
        #singleton
        src/singleton/Random.cpp
        #rest
        src/Blinky.cpp
        src/Entity.cpp
        src/Ghost.cpp
        src/Level.cpp
        src/LevelLoader.cpp
        src/Model.cpp
        src/NodeMap.cpp
        src/Pacman.cpp
        src/PathGenerator.cpp
        src/PathNode.cpp
        src/Score.cpp
        src/TypeMap.cpp
)

add_library(pacmanLogicLibrary ${SRC})
target_include_directories(pacmanLogicLibrary PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

