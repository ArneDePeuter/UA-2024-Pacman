#ifndef PACMANSFML_PACMANSFMLEXCEPTION_H
#define PACMANSFML_PACMANSFMLEXCEPTION_H

#include <iostream>

class PacmanSfmlException : public std::exception {
public:
    [[nodiscard]] virtual std::string what() = 0;
};


#endif //PACMANSFML_PACMANSFMLEXCEPTION_H
