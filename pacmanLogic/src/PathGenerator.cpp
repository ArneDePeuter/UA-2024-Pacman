#include "../include/pacmanLogic/PathGenerator.h"
#include <limits>
#include "../include/pacmanLogic/singleton/Random.h"

// inspired by: https://www.youtube.com/watch?v=-L-WgKMFuhE&t=313s
std::forward_list<std::shared_ptr<PathNode>> PathGenerator::AStar(const std::shared_ptr<PathNode>& start, const std::shared_ptr<PathNode>& end) {
    if ( start == nullptr || end == nullptr || start == end) {
        return {};
    }

    std::forward_list<std::shared_ptr<PathNode>> open;
    std::forward_list<std::shared_ptr<PathNode>> closed;
    std::unordered_map<std::shared_ptr<PathNode>, float> fCostMap;
    std::unordered_map<std::shared_ptr<PathNode>, std::shared_ptr<PathNode>> parentMap;

    // add start node to open
    open.push_front(start);

    while (true) {
        // current = node in OPEN with the lowest f_cost
        std::shared_ptr<PathNode> current;
        float lowestFCost = std::numeric_limits<float>::max();
        for (const std::shared_ptr<PathNode> &node: open) {
            float fCost = fCostMap[node];
            if (fCost < lowestFCost) {
                lowestFCost = fCost;
                current = node;
            }
        }

        // remove current from OPEN
        open.remove(current);
        // add current to closed
        closed.push_front(current);

        // if current is the target node // path has been found
        if (current == end) {
            break;
        }

        // foreach neighbour of the current node
        for (Direction dir: allDirections(true)) {
            std::shared_ptr<PathNode> neighbour = current->getNeighbour(dir);
            // if neighbour is not traversable or in closed skip to next neighbour
            if (neighbour == nullptr) continue;
            if (std::find(closed.begin(), closed.end(), neighbour) != closed.end()) continue;

            // calculate the fCost
            float gCost = neighbour->getDist(*start); // distance from start node
            float hCost = neighbour->getDist(*end); // distance from end node
            float fCost = gCost + hCost;

            // if new path to neighbour is shorter or neighbour is not in OPEN
            if (fCost < fCostMap[neighbour] || std::find(open.begin(), open.end(), neighbour) == open.end()) {
                fCostMap[neighbour] = fCost; // set f cost neighbour
                parentMap[neighbour] = current; // set parent of neighbour to current

                // if neighbour not in open
                if (std::find(open.begin(), open.end(), neighbour) == open.end()) {
                    open.push_front(neighbour);
                }
            }
        }
    }

    std::forward_list<std::shared_ptr<PathNode>> path;
    std::shared_ptr<PathNode> child = end;
    while (parentMap[child] != nullptr) {
        path.push_front(child);
        child = parentMap[child];
    }
    return path;
}

std::forward_list<std::shared_ptr<PathNode>> PathGenerator::RandomPath(const std::shared_ptr<PathNode> &start, int size) {
    if (start == nullptr) {
        return {};
    }

    std::vector<std::shared_ptr<PathNode>> pathVec;
    std::vector<Direction> dirVec = allDirections(true);

    int counter = 0;
    std::shared_ptr<PathNode> currNode = start;
    Random &random = Random::getInstance();
    while (counter < size) {
        int index = random.getRandomInt(0, 3);
        std::shared_ptr<PathNode> nextNode = currNode->getNeighbour(dirVec[index]);
        if (nextNode == nullptr) continue;
        if (!nextNode->isWalkableByPacman()) continue; //generate a random path that is walkable by pacman
        pathVec.push_back(currNode);
        currNode = nextNode;
        counter++;
    }

    std::forward_list<std::shared_ptr<PathNode>> path;
    for (size_t i = pathVec.size() - 1; i != 0; i--) {
        path.push_front(pathVec[i]);
    }
    return path;
}