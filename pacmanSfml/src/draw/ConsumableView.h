#ifndef PACMANSFML_CONSUMABLEVIEW_H
#define PACMANSFML_CONSUMABLEVIEW_H

#include <pacmanLogic/model/Consumable.h>
#include "View.h"

class ConsumableView: public View {
private:
    bool consumed;
    sf::Sprite sprite;
public:
    ConsumableView(std::shared_ptr<Camera> camera, std::shared_ptr<sf::Texture> texture, const std::shared_ptr<Consumable> &consumable);
public:
    void handleEvent(SubjectEvent event) override;
    void draw(sf::RenderTarget &target) override;
public:
    bool isConsumed() const;
};


#endif //PACMANSFML_CONSUMABLEVIEW_H
