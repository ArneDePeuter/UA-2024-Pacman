#ifndef PACMANSFML_LEVELVIEWMANAGER_H
#define PACMANSFML_LEVELVIEWMANAGER_H

#include <forward_list>
#include "../draw/PacmanView.h"
#include "../draw/PathNodeView.h"
#include "../draw/GhostView.h"
#include "../draw/ConsumableView.h"
#include <pacmanLogic/Level.h>
#include <pacmanLogic/factory/ViewFactory.h>
#include <memory>

class LevelViewManager: public DrawAble, public ViewFactory {
private:
    std::shared_ptr<Camera> camera;
    std::shared_ptr<PacmanView> pacmanView;
    std::forward_list<std::shared_ptr<GhostView>> ghostViews;
    std::forward_list<std::shared_ptr<PathNodeView>> pathNodeViews;
    std::forward_list<std::shared_ptr<ConsumableView>> consumableViews;
public:
    LevelViewManager(std::shared_ptr<Camera> camera);
public:
    void draw(sf::RenderTarget &target) override;
    void updateAnimations(float deltaTimeSeconds);
public:
    void createPacmanView(Pacman &pacman) override;
    void createBlinkyView(Blinky &blinky) override;
    void createDotView(Dot &dot) override;
    void createPowerDotView(PowerDot &powerDot) override;
    void createPathNodeView(PathNode &pathNode) override;
};


#endif //PACMANSFML_LEVELVIEWMANAGER_H
