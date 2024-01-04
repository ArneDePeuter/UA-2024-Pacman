#ifndef PACMANSFML_ANIMATOR_H
#define PACMANSFML_ANIMATOR_H

#include <unordered_map>
#include <SFML/Graphics.hpp>
#include <vector>

class Animator {
private:
    std::shared_ptr<std::unordered_map<int, std::vector<sf::Texture>>> animations;
    int currentAnimation;
    int frame;
    float counter;
    float frameDurationSeconds;
    bool expiredTexture;
public:
    explicit Animator(std::shared_ptr<std::unordered_map<int, std::vector<sf::Texture>>> animations);
public:
    /**
     * Update the animator by a given deltaTime in seconds.
     * @param deltaTimeSeconds
     */
    void update(float deltaTimeSeconds);
    /**
     * Set the animation
     * @param animation
     */
    void setAnimation(int animation);
public:
    /**
     * Get the current frame and make expired false
     * @return
     */
    [[nodiscard]] const sf::Texture &getFrame();
    /**
     * Check if the current texture of the owner is expired
     * @return
     */
    [[nodiscard]] bool isExpiredTexture() const;
};


#endif //PACMANSFML_ANIMATOR_H
