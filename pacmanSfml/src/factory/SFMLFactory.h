#ifndef PACMANSFML_SFMLFACTORY_H
#define PACMANSFML_SFMLFACTORY_H

#include <SFML/Graphics.hpp>
#include "../Button.h"

class SFMLFactory {
private:
    sf::Font arial;
public:
    explicit SFMLFactory(const std::string &sfmlFolder);
public:
    Button createButton(float x, float y, float width, float height, const std::string &textString, const std::function<void()>& pressFunction) const;
};


#endif //PACMANSFML_SFMLFACTORY_H
