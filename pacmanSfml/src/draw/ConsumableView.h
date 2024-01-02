#ifndef PACMANSFML_CONSUMABLEVIEW_H
#define PACMANSFML_CONSUMABLEVIEW_H

#include "SpriteView.h"
#include <pacmanLogic/model/Consumable.h>

class ConsumableView: public SpriteView {
private:
    bool consumed;
    sf::Texture texture;
public:
    explicit ConsumableView(const sf::Texture &texture, const std::shared_ptr<Consumable> &consumable);
public:
    void handleEvent(SubjectEvent event) override;
    void draw(sf::RenderWindow &window) override;
};


#endif //PACMANSFML_CONSUMABLEVIEW_H
