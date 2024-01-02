#ifndef PACMANSFML_SFMLCONTAINER_H
#define PACMANSFML_SFMLCONTAINER_H

#include <SFML/Graphics.hpp>

struct SFMLData {
    sf::Font font;
    sf::Texture pacmanTexture;
    sf::Texture dotTexture;
    sf::Texture powerDotTexture;
    explicit SFMLData(const std::string &sfmlFolder);
    SFMLData() = default;
};

class SFMLContainer {
private:
    std::string targetFolder;
    std::unordered_map<std::string, SFMLData> data;
private:
    explicit SFMLContainer() = default;
    virtual ~SFMLContainer() = default;
public:
    SFMLContainer(const SFMLContainer&) = delete;
    SFMLContainer& operator=(const SFMLContainer&) = delete;
public:
    static SFMLContainer &getInstance();
public:
    void setTargetFolder(const std::string &targetFolder);
public:
    const sf::Font &getFont();
    const sf::Texture &getPacmanTexture();
    const sf::Texture &getDotTexture();
    const sf::Texture &getPowerDotTexture();
};


#endif //PACMANSFML_SFMLCONTAINER_H
