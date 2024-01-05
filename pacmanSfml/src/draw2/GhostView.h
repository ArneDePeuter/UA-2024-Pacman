#ifndef PACMANSFML_GHOSTVIEW_H
#define PACMANSFML_GHOSTVIEW_H

#include "EntityView.h"
#include <pacmanLogic/listener/ChangedGhostStateListener.h>
#include "Animator.h"

class GhostView: public EntityView, public ChangedGhostStateListener {
private:
    GhostState ghostState;
    Animator animator;
    sf::Sprite sprite;
public:
    GhostView(const std::shared_ptr<Camera> &camera, float worldX, float worldY, Direction direction, GhostState ghostState, Animator animator);
public:
    bool onChangedGhostState(GhostState state) override;
public:
    void updateAnimation(float deltaTimeSeconds);
public:
    void draw(sf::RenderTarget &target) override;
public:
    static int animHash(Direction direction, GhostState state);
};


#endif //PACMANSFML_GHOSTVIEW_H
