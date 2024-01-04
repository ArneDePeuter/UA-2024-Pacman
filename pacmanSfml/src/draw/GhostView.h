#ifndef PACMANSFML_GHOSTVIEW_H
#define PACMANSFML_GHOSTVIEW_H

#include "View.h"
#include <pacmanLogic/model/Ghost.h>
#include "Animator.h"

class GhostView: public View {
private:
    bool updatePosition;
    bool updateAnimation;
    sf::Sprite sprite;
    Animator animator;
    std::shared_ptr<Ghost> ghost;
public:
    GhostView(std::shared_ptr<Camera> camera, Animator animator, std::shared_ptr<Ghost> ghost);
public:
    static int hash(GhostState state, Direction dir);
public:
    void update(float deltaTimeSeconds);
    void handleEvent(SubjectEvent event) override;
    void draw(sf::RenderTarget &target) override;
};

#endif //PACMANSFML_GHOSTVIEW_H
