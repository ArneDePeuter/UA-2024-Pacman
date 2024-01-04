#ifndef PACMANSFML_SFMLOPENERROR_H
#define PACMANSFML_SFMLOPENERROR_H

#include "PacmanSfmlException.h"

class SFMLOpenError: public PacmanSfmlException {
private:
    std::string filename;
public:
    explicit SFMLOpenError(const std::string &filename): filename(filename) {}
public:
    [[nodiscard]] std::string what() override {
        return "Failed to load sfml object at location: " + filename;
    }
};

#endif //PACMANSFML_SFMLOPENERROR_H
