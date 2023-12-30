#ifndef PACMAN4_FILEERROR_H
#define PACMAN4_FILEERROR_H

#include "PacmanException.h"

class FileError : public PacmanException {
protected:
    std::string filename;
public:
    explicit FileError(const std::string &filename) : filename(filename) {};
};

class OpenError : public FileError {
public:
    explicit OpenError(const std::string &filename) : FileError(filename) {};
public:
    [[nodiscard]] std::string what() override {
        return "Failed to open file with filename: " + filename;
    }
};


#endif //PACMAN4_FILEERROR_H
