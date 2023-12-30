#ifndef PACMAN4_LEVELLOADER_H
#define PACMAN4_LEVELLOADER_H

#include "Level.h"

class LevelLoader {
public:
    static Level fromJson(const std::string &filename, const std::shared_ptr<Score> &score);
};


#endif //PACMAN4_LEVELLOADER_H
