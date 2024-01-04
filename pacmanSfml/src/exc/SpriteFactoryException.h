#ifndef PACMANSFML_SPRITEFACTORYEXCEPTION_H
#define PACMANSFML_SPRITEFACTORYEXCEPTION_H

#include "PacmanSfmlException.h"

class SpriteFactoryException: public PacmanSfmlException {
private:
    int row, col;
public:
    explicit SpriteFactoryException(int row, int col): row(row), col(col) {}
public:
    [[nodiscard]] std::string what() override {
        return "Failed to construct sprite at location: " + std::to_string(row) + ", " + std::to_string(col);
    }
};


#endif //PACMANSFML_SPRITEFACTORYEXCEPTION_H
