#ifndef PACMANSFML_SPRITESHEETOPENERROR_H
#define PACMANSFML_SPRITESHEETOPENERROR_H

#include "PacmanSfmlException.h"

class SpriteSheetOpenError: public PacmanSfmlException {
private:
    std::string filename;
public:
    explicit SpriteSheetOpenError(const std::string &filename): filename(filename) {}
public:
    [[nodiscard]] std::string what() override {
        return "Failed to open spriteSheet at location: " + filename;
    }
};

#endif //PACMANSFML_SPRITESHEETOPENERROR_H
