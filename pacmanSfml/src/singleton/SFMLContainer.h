#ifndef PACMANSFML_SFMLCONTAINER_H
#define PACMANSFML_SFMLCONTAINER_H

#include <SFML/Graphics.hpp>

struct SFMLData {
    sf::Font font;
    sf::Texture pacmanTexture;
    sf::Texture blinkyTexture;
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
    [[nodiscard]] const sf::Font &getFont();
    [[nodiscard]] const sf::Texture &getPacmanTexture();
    [[nodiscard]] const sf::Texture &getBlinkyTexture();
    [[nodiscard]] const sf::Texture &getDotTexture();
    [[nodiscard]] const sf::Texture &getPowerDotTexture();
};


#endif //PACMANSFML_SFMLCONTAINER_H
