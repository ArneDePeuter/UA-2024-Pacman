#ifndef PACMANSFML_SFMLCONTAINER_H
#define PACMANSFML_SFMLCONTAINER_H

#include <SFML/Graphics.hpp>

class SFMLContainer {
private:
    sf::Image spriteSheetImage;
    std::unordered_map<int, std::vector<sf::Texture>> pacmanAnimations;
    sf::Texture powerDotTexture;
    sf::Texture dotTexture;
    std::unordered_map<int, std::vector<sf::Texture>> blinkyAnimations;
    ///////////////
    std::vector<sf::Texture> mainTextures;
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
    [[nodiscard]] const std::unordered_map<int, std::vector<sf::Texture>> &getBlinkyAnimations() const;
    [[nodiscard]] const sf::Texture &getDotTexture() const;
    [[nodiscard]] const sf::Texture &getPowerDotTexture() const;
    [[nodiscard]] const std::vector<sf::Texture> &getMainTextures() const;
public:
    static std::vector<sf::Texture> loadFolder(const std::string &folder);
private:
    sf::Texture loadTexture(int row, int col);
};


#endif //PACMANSFML_SFMLCONTAINER_H
