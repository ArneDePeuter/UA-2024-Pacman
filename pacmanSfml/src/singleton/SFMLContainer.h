#ifndef PACMANSFML_SFMLCONTAINER_H
#define PACMANSFML_SFMLCONTAINER_H

#include <SFML/Graphics.hpp>

class SFMLContainer {
private:
    sf::Image spriteSheetImage;
    std::shared_ptr<std::unordered_map<int, std::vector<sf::Texture>>> pacmanAnimations;
    std::shared_ptr<sf::Texture> powerDotTexture;
    std::shared_ptr<sf::Texture> dotTexture;
    std::shared_ptr<std::unordered_map<int, std::vector<sf::Texture>>> blinkyAnimations;
    ///////////////
    std::shared_ptr<std::vector<sf::Texture>> mainTextures;
    std::shared_ptr<std::vector<sf::Texture>> pausedTextures;
    std::shared_ptr<sf::Texture> victoryTexture;
    std::shared_ptr<sf::Texture> leaderBoardTexture;
    std::shared_ptr<sf::Texture> lossTexture;
    std::shared_ptr<sf::Texture> playTexture;
    std::shared_ptr<sf::Texture> levelSelectTexture;
    std::shared_ptr<sf::Texture> usernameTexture;
    ///////////////
    sf::Font pacFont;
private:
    explicit SFMLContainer() = default;
    virtual ~SFMLContainer() = default;
public:
    SFMLContainer(const SFMLContainer&) = delete;
    SFMLContainer& operator=(const SFMLContainer&) = delete;
public:
    static SFMLContainer &getInstance();
public:
    void load(const std::string &assets);
public:
    [[nodiscard]] std::shared_ptr<std::unordered_map<int, std::vector<sf::Texture>>> getPacmanAnimations() const;
    [[nodiscard]] std::shared_ptr<std::unordered_map<int, std::vector<sf::Texture>>> getBlinkyAnimations() const;
    [[nodiscard]] std::shared_ptr<sf::Texture> getDotTexture() const;
    [[nodiscard]] std::shared_ptr<sf::Texture> getPowerDotTexture() const;
    [[nodiscard]] std::shared_ptr<std::vector<sf::Texture>> getMainTextures() const;
    [[nodiscard]] sf::Text createText(const std::string &text, int size) const;
    [[nodiscard]] std::shared_ptr<sf::Texture> getVictoryTexture() const;
    [[nodiscard]] std::shared_ptr<sf::Texture> getLeaderBoardTexture() const;
    [[nodiscard]] std::shared_ptr<sf::Texture> getLossTexture() const;
    [[nodiscard]] std::shared_ptr<sf::Texture> getPlayTexture() const;
    [[nodiscard]] std::shared_ptr<sf::Texture> getLevelSelectTexture() const;
    [[nodiscard]] std::shared_ptr<sf::Texture> getUserNameTexture() const;
    [[nodiscard]] std::shared_ptr<std::vector<sf::Texture>> getPausedTextures() const;
public:
    static std::vector<sf::Texture> loadFolder(const std::string &folder);
private:
    sf::Texture loadTexture(int row, int col);
};


#endif //PACMANSFML_SFMLCONTAINER_H
