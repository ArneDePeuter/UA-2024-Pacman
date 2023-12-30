cmake_minimum_required(VERSION 3.26)
project(pacman4)

set(CMAKE_CXX_STANDARD 17)

add_executable(pacman4
        main.cpp
        src/Level.cpp
        src/enum/Direction.h
        src/datastruct/Pos.cpp
        src/enum/MapType.h
        src/Pacman.cpp
        src/Entity.cpp
        src/PathNode.cpp
        src/Model.cpp
        src/enum/Direction.cpp
        src/PathGenerator.cpp
        src/singleton/Random.h
        src/singleton/Random.cpp
        src/Ghost.cpp
        src/enum/GhostState.h
        src/Blinky.cpp
        src/TypeMap.cpp
        src/NodeMap.cpp
        src/Score.cpp
        src/exc/FileError.h
        src/exc/PacmanException.h
        src/LevelLoader.cpp
        lib/json.hpp
)
