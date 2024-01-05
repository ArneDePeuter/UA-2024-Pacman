#ifndef PACMAN4_LEVELLOADER_H
#define PACMAN4_LEVELLOADER_H

#include "../Level.h"
#include "../Map.h"
#include "ViewFactory.h"

class LevelFactory {
public:
    /**
     * Create a level from a given filename which is a json file
     * @param filename
     * @param score
     * @return
     */
    static Level fromJson(const std::string &filename, std::shared_ptr<ViewFactory> viewFactory);
    /**
     * Create a map from a given 2d vector containing string values
     * @param mapVec
     * @return
     */
    static Map createMap(const std::vector<std::vector<std::string>> &mapVec, std::shared_ptr<ViewFactory> viewFactory, std::shared_ptr<Score> score);
};


#endif //PACMAN4_LEVELLOADER_H
