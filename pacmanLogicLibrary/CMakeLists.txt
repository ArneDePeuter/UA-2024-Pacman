cmake_minimum_required(VERSION 3.26)
project(pacmanLogicLibrary)

set(CMAKE_CXX_STANDARD 17)

set(SRC
        #datastruct
        src/datastruct/Pos.cpp
        #enum
        src/enum/Direction.cpp
        src/enum/GhostState.h
        #exc
        src/exc/FileError.h
        src/exc/PacmanException.h
        #singleton
        src/singleton/Random.cpp
        #factory
        src/factory/LevelFactory.cpp
        #rest
        src/model/entity/ghost/Blinky.cpp
        src/model/entity/Entity.cpp
        src/model/entity/ghost/Ghost.cpp
        src/Level.cpp
        src/model/Model.cpp
        src/model/entity/Pacman.cpp
        src/PathGenerator.cpp
        src/model/other/PathNode.cpp
        src/model/consumable/Consumable.h
        src/model/consumable/Consumable.cpp
        src/model/consumable/Dot.cpp
        src/model/consumable/powerup/PowerDot.cpp
        src/Map.cpp
        src/factory/ViewFactory.h
        src/Leaderboard.cpp
        src/Subject.cpp
        src/enum/SubjectEvent.h
        src/Observer.h
        src/Stopwatch.cpp
)

add_library(pacmanLogicLibrary ${SRC})
target_include_directories(pacmanLogicLibrary PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

