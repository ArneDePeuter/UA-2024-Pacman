#include "../../include/pacmanLogic/factory/LevelFactory.h"
#include <fstream>
#include "../../include/pacmanLogic/exc/FileError.h"
#include "../../lib/json.hpp"
#include <filesystem>

using namespace nlohmann;

Level LevelFactory::fromJson(const std::string &filename, std::shared_ptr<ViewFactory> viewFactory) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw OpenError(filename);
    }
    json jsonContent;
    file >> jsonContent;

    std::shared_ptr<Score> score = std::make_shared<Score>();
    Map map = createMap(jsonContent["map"], viewFactory, score);

    std::vector<float> pacPos = jsonContent["pacman"]["pos"];
    float pacSpeed = jsonContent["pacman"]["speed"];
    std::shared_ptr<PathNode> pacStartNode = map.getPathNode(Pos(pacPos[0], pacPos[1]));
    if (pacStartNode==nullptr) std::cout << "PACMAN START NODE NOT FOUND\n";
    std::shared_ptr<Pacman> pacman = std::make_shared<Pacman>(pacStartNode, pacSpeed);
    viewFactory->createPacmanView(*pacman);

    const std::shared_ptr<PathNode> &respawn = map.getGhostRespawn();
    std::forward_list<std::shared_ptr<Ghost>> ghosts;
    for (const auto &ghost: jsonContent["ghosts"]) {
        std::string type = ghost["type"];
        std::vector<float> ghostPos = ghost["pos"];
        float ghostSpeed = ghost["speed"];
        std::shared_ptr<PathNode> ghostStartNode = map.getPathNode(Pos(ghostPos[0], ghostPos[1]));
        if (ghostStartNode==nullptr) std::cout << "GHOST START NODE NOT FOUND\n";

        if (type == "blinky") {
            std::shared_ptr<Blinky> blinky = std::make_shared<Blinky>(ghostStartNode, ghostSpeed, respawn, GhostState::frozen, 10, pacman);
            blinky->subscribeKilledEvent(score);
            viewFactory->createBlinkyView(*blinky);
            ghosts.push_front(blinky);
        }
    }
    std::filesystem::path pathObj(filename);

    return {pathObj.stem().string(), pacman, ghosts, map, score, jsonContent["lives"], std::move(viewFactory)};
}

Map LevelFactory::createMap(const std::vector<std::vector<std::string>> &mapVec, std::shared_ptr<ViewFactory> viewFactory, std::shared_ptr<Score> score) {
    int width = (int)mapVec.at(0).size();
    int height = (int)mapVec.size();
    Map map(width, height);
    std::forward_list<std::shared_ptr<PathNode>> pathNodes;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            const std::string &s = mapVec[y][x];
            if (s == "*") {
                std::shared_ptr<Dot> dot = std::make_shared<Dot>(Pos((float)x, (float)y));
                map.addConsumable(dot);
                dot->subscribePointEvent(score);
                viewFactory->createDotView(*dot);
            } else if (s == "@") {
                std::shared_ptr<PowerDot> powerDot = std::make_shared<PowerDot>(Pos((float)x, (float)y));
                map.addConsumable(powerDot);
                powerDot->subscribePointEvent(score);
                viewFactory->createPowerDotView(*powerDot);
            }

            if (x == 0 || x == width - 1 || y == 0 || y == height - 1 || s == "#") continue;

            bool top = mapVec[y-1][x] == "#";
            bool bottom = mapVec[y+1][x] == "#";
            bool left = mapVec[y][x-1] == "#";
            bool right = mapVec[y][x+1] == "#";

            if ((top ^ bottom) || (left ^ right) || (!top && !bottom && !left && !right)) {
                std::shared_ptr<PathNode> newNode = std::make_shared<PathNode>(Pos((float)x,(float)y), s!="G");
                map.addPathNode(newNode);
                pathNodes.push_front(newNode);
                if (s == "S") {
                    map.setGhostRespawn(newNode);
                }
            }
        }
    }

    // connect pathNodes properly horizontal
    for (int y = 0; y < height; y++) {
        std::shared_ptr<PathNode> prevNode;
        for (int x = 0; x < width; x++) {
            std::shared_ptr<PathNode> currNode = map.getPathNode(Pos((float)x,(float)y));
            if (currNode == nullptr) {
                if (mapVec[y][x] == "#") {
                    prevNode = nullptr;
                }
                continue;
            }

            if (prevNode != nullptr) {
                prevNode->setNeighbour(Direction::right, currNode);
                currNode->setNeighbour(Direction::left, prevNode);
            }
            prevNode = currNode;
        }
    }

    // connect pathNodes properly vertical
    for (int x = 0; x < width; x++) {
        std::shared_ptr<PathNode> prevNode;
        for (int y = 0; y < height; y++) {
            std::shared_ptr<PathNode> currNode = map.getPathNode(Pos((float)x,(float)y));
            if (currNode == nullptr) {
                if (mapVec[y][x] == "#") {
                    prevNode = nullptr;
                }
                continue;
            }

            if (prevNode != nullptr) {
                prevNode->setNeighbour(Direction::down, currNode);
                currNode->setNeighbour(Direction::up, prevNode);
            }
            prevNode = currNode;
        }
    }

    for (const auto &pathNode: pathNodes) {
        viewFactory->createPathNodeView(*pathNode);
    }

    return map;
}