#ifndef PACMANSFML_FILEOPENERROR_H
#define PACMANSFML_FILEOPENERROR_H

#include "PacmanSfmlException.h"

class FileOpenError: public PacmanSfmlException {
private:
    std::string filename;
public:
    explicit FileOpenError(const std::string &filename): filename(filename) {}
public:
    [[nodiscard]] std::string what() override {
        return "Failed to open file at location: " + filename;
    }
};

#endif //PACMANSFML_FILEOPENERROR_H
