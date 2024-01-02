#ifndef PACMAN4_PACMANEXCEPTION_H
#define PACMAN4_PACMANEXCEPTION_H

#include <iostream>

class PacmanException : public std::exception {
public:
    [[nodiscard]] virtual std::string what() = 0;
};

#endif //PACMAN4_PACMANEXCEPTION_H
