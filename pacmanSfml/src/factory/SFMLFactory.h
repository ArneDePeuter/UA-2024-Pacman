#ifndef PACMANSFML_SFMLFACTORY_H
#define PACMANSFML_SFMLFACTORY_H

#include <SFML/Graphics.hpp>
#include "../Button.h"
#include <pacmanLogic/factory/ViewFactory.h>
#include "../view/LevelView.h"

class SFMLFactory: public ViewFactory {
private:
    sf::Font arial;
    sf::Texture pacmanTexture;
    sf::Texture dotTexture;
    sf::Texture powerDotTexture;
    std::shared_ptr<LevelView> levelView;
public:
    explicit SFMLFactory(const std::string &sfmlFolder);
public:
    Button createButton(float x, float y, float width, float height, const std::string &textString, const std::function<void()>& pressFunction) const;
public:
    void newLevel();
    const std::shared_ptr<LevelView> &getLevelView() const;
public:
    void createPacmanView(const std::shared_ptr<Pacman> &pacman) override;
    void createBlinkyView(const std::shared_ptr<Blinky> &blinky) override;
    void createDotView(const std::shared_ptr<Dot> &dot) override;
    void createPowerDotView(const std::shared_ptr<PowerDot> &powerDot) override;
    void createPathNodeView(const std::shared_ptr<PathNode> &pathNode) override;
};


#endif //PACMANSFML_SFMLFACTORY_H
