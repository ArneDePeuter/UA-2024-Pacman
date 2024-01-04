#ifndef PACMANSFML_SFMLCONTAINER_H
#define PACMANSFML_SFMLCONTAINER_H

#include <SFML/Graphics.hpp>
#include "../draw/PacmanView.h"

class SFMLContainer {
private:
    sf::Image spriteSheetImage;
    std::unordered_map<int, std::vector<sf::Texture>> pacmanAnimations;
    sf::Texture powerDotTexture;
    sf::Texture dotTexture;
    sf::Texture blinkyTexture;
    std::string targetFolder;
private:
    explicit SFMLContainer() = default;
    virtual ~SFMLContainer() = default;
public:
    SFMLContainer(const SFMLContainer&) = delete;
    SFMLContainer& operator=(const SFMLContainer&) = delete;
public:
    static SFMLContainer &getInstance();
public:
    void load(const std::string &spriteSheet);
public:
    [[nodiscard]] const std::unordered_map<int, std::vector<sf::Texture>> &getPacmanAnimations() const;
    [[nodiscard]] const sf::Texture &getBlinkyTexture() const;
    [[nodiscard]] const sf::Texture &getDotTexture() const;
    [[nodiscard]] const sf::Texture &getPowerDotTexture() const;
private:
    sf::Texture loadTexture(int row, int col);
};


#endif //PACMANSFML_SFMLCONTAINER_H
