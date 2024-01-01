#ifndef PACMANSFML_FACTORYEXCEPTION_H
#define PACMANSFML_FACTORYEXCEPTION_H

#include "PacmanSfmlException.h"

class FactoryException: public PacmanSfmlException {
private:
    std::string filename;
public:
    explicit FactoryException(const std::string &filename): filename(filename) {}
public:
    [[nodiscard]] std::string what() override {
        return "Failed to construct sfml-object at location: " + filename;
    }
};


#endif //PACMANSFML_FACTORYEXCEPTION_H
