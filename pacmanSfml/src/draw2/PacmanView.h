#ifndef PACMANSFML_PACMANVIEW_H
#define PACMANSFML_PACMANVIEW_H

#include "EntityView.h"
#include "Animator.h"

class PacmanView: public EntityView {
private:
    Animator animator;
    sf::Sprite sprite;
public:
    PacmanView(const std::shared_ptr<Camera> &camera, float worldX, float worldY, Direction direction, Animator animator);
public:
    void updateAnimation(float deltaTimeSeconds);
public:
    void draw(sf::RenderTarget &target) override;
public:
    static int animHash(Direction direction);
};


#endif //PACMANSFML_PACMANVIEW_H
