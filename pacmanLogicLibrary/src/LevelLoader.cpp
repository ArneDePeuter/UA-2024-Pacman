#include "LevelLoader.h"
#include <fstream>
#include "./exc/FileError.h"
#include "../lib/json.hpp"
#include "NodeMap.h"
#include "Blinky.h"

using namespace nlohmann;

Level LevelLoader::fromJson(const std::string &filename, const std::shared_ptr<Score> &score) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw OpenError(filename);
    }
    json jsonContent;
    file >> jsonContent;

    std::vector<std::vector<MapType>> typeMapVec;
    std::vector<std::vector<std::string>> stringTypeMap = jsonContent["map"];
    for (const auto &stringRow: stringTypeMap) {
        std::vector<MapType> row;
        for (const auto &s: stringRow) {
            MapType newType = MapType::air;
            if (s == "#") {
                newType = MapType::wall;
            } else if (s == "g") {
                newType = MapType::gate;
            } else if (s == "c") {
                newType = MapType::coin;
            } else if (s == "f") {
                newType = MapType::fruit;
            } else if (s == "i") {
                newType = MapType::iceBlock;
            } else if (s == "p") {
                newType = MapType::prisonSpawn;
            }
            row.push_back(newType);
        }
        typeMapVec.push_back(row);
    }

    TypeMap typeMap(typeMapVec);
    NodeMap nodeMap(typeMap);

    std::vector<int> pacPos = jsonContent["pacmanLogicLibrary"]["pos"];
    float pacSpeed = jsonContent["pacmanLogicLibrary"]["speed"];
    const std::shared_ptr<PathNode> &pacStartNode = nodeMap.getNode(pacPos[0], pacPos[1]);
    std::shared_ptr<Pacman> pacman = std::make_shared<Pacman>(pacStartNode, pacSpeed);

    const std::shared_ptr<PathNode> &prisonSpawn = nodeMap.getPrisonSpawn();
    std::forward_list<std::shared_ptr<Ghost>> ghosts;
    for (const auto &ghost: jsonContent["ghosts"]) {
        std::string type = ghost["type"];
        std::vector<float> ghostPos = ghost["pos"];
        float ghostSpeed = ghost["speed"];
        const std::shared_ptr<PathNode> &ghostStartNode = nodeMap.getNode(pacPos[0], pacPos[1]);

        //TODO: throw custom exception when invalid ghost type
        std::shared_ptr<Ghost> ghostModel;
        if (type == "blinky") {
            ghostModel = std::make_shared<Blinky>(ghostStartNode, ghostSpeed, GhostState::frozen, prisonSpawn, pacman);
        }
        ghosts.push_front(ghostModel);
    }

    return {pacman, ghosts, typeMap, score};
}
