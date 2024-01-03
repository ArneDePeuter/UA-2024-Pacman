#ifndef PACMANSFML_LEVELVIEWMANAGER_H
#define PACMANSFML_LEVELVIEWMANAGER_H

#include <forward_list>
#include "PacmanView.h"
#include "PathNodeView.h"
#include "GhostView.h"
#include <pacmanLogic/Level.h>
#include <pacmanLogic/factory/ViewFactory.h>
#include <memory>

class LevelViewManager: public DrawAble, public ViewFactory {
private:
    std::shared_ptr<Camera> camera;
    std::shared_ptr<Level> level;
    std::shared_ptr<PacmanView> pacmanView;
    std::forward_list<std::shared_ptr<GhostView>> ghostViews;
    std::forward_list<std::shared_ptr<PathNodeView>> pathNodeViews;
public:
    LevelViewManager(int screenWidth, int screenHeight, int mapWidth, int mapHeight);
public:
    void draw(sf::RenderWindow &window) override;
public:
    void createPacmanView(std::shared_ptr<Pacman> pacman) override;
    void createBlinkyView(std::shared_ptr<Blinky> blinky) override;
    void createDotView(std::shared_ptr<Dot> dot) override;
    void createPowerDotView(std::shared_ptr<PowerDot> powerDot) override;
    void createPathNodeView(std::shared_ptr<PathNode> pathNode) override;
public:
    void setLevel(std::shared_ptr<Level> newLevel);
};


#endif //PACMANSFML_LEVELVIEWMANAGER_H
