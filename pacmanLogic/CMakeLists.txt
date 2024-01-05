cmake_minimum_required(VERSION 3.26)
project(pacmanLogic)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    # datastruct
    ${CMAKE_CURRENT_SOURCE_DIR}/src/datastruct/Pos.cpp
    # enum
    ${CMAKE_CURRENT_SOURCE_DIR}/src/enum/Direction.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/pacmanLogic/enum/GhostState.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/pacmanLogic/enum/SubjectEvent.h
    # exc
    ${CMAKE_CURRENT_SOURCE_DIR}/include/pacmanLogic/exc/FileError.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/pacmanLogic/exc/PacmanException.h
    # event
    ${CMAKE_CURRENT_SOURCE_DIR}/include/pacmanLogic/event/EventHandlerBase.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/pacmanLogic/event/EventHandler.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/pacmanLogic/event/Event.h
    # singleton
    ${CMAKE_CURRENT_SOURCE_DIR}/src/singleton/Random.cpp
    # factory
    ${CMAKE_CURRENT_SOURCE_DIR}/src/factory/LevelFactory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/pacmanLogic/factory/ViewFactory.h
    # model
    ${CMAKE_CURRENT_SOURCE_DIR}/src/model/Blinky.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/model/Entity.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/model/Ghost.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/model/Model.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/model/Pacman.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/model/PathNode.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/model/Consumable.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/model/Dot.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/model/EffectConsumable.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/model/PowerDot.cpp
    # rest
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Level.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/PathGenerator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Map.cpp
        src/singleton/Leaderboard.cpp
    # listener
        include/pacmanLogic/listener/MoveListener.h
        include/pacmanLogic/listener/MoveListener.h
        include/pacmanLogic/listener/PointsListener.h
        include/pacmanLogic/listener/ChangedDirectionListener.h
        include/pacmanLogic/listener/ChangedGhostStateListener.h
        src/Score.cpp
        include/pacmanLogic/listener/ConsumedListener.h
        src/datastruct/LeaderBoardDataPoint.cpp
        src/model/GhostStateManipulator.cpp
)

add_library(pacmanLogic SHARED ${SOURCES})

target_include_directories(pacmanLogic PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include/pacmanLogic>
)

install(TARGETS pacmanLogic LIBRARY DESTINATION lib)
install(DIRECTORY include/ DESTINATION include)

# Create an executable using the library
#add_executable(pacmanExecutable ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp)
# Link the executable with the library
#target_link_libraries(pacmanExecutable PRIVATE pacmanLogic)