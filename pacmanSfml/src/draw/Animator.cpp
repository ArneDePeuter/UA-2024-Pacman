#include "Animator.h"
#include <utility>

Animator::Animator(std::shared_ptr<std::unordered_map<int, std::vector<sf::Texture>>> animations)
: animations(std::move(animations)), currentAnimation(0), frame(0), counter(0), expiredTexture(true), frameDurationSeconds(0.2f) {}

const sf::Texture &Animator::getFrame() {
    expiredTexture = false;
    return (*animations)[currentAnimation][frame];
}


void Animator::update(float deltaTimeSeconds) {
    counter += deltaTimeSeconds;

    if (counter<frameDurationSeconds) return;

    int b4 = frame;
    while (counter > frameDurationSeconds) {
        frame++;
        if (frame > (*animations)[currentAnimation].size() - 1) {
            frame = 0;
        }
        counter -= frameDurationSeconds;
    }
    expiredTexture = b4!=frame;
    counter = 0;
}


void Animator::setAnimation(int animation) {
    currentAnimation = animation;
    if (frame > (*animations)[currentAnimation].size() - 1) {
        frame = 0;
    }
    expiredTexture = true;
}


bool Animator::isExpiredTexture() const {
    return expiredTexture;
}

