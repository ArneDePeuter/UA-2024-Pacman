#ifndef PACMANSFML_CONSUMABLEVIEW_H
#define PACMANSFML_CONSUMABLEVIEW_H

#include <pacmanLogic/model/Consumable.h>
#include <pacmanLogic/listener/ConsumedListener.h>
#include "ModelView.h"

class ConsumableView: public ModelView, public ConsumedListener {
private:
    bool consumed;
    sf::Texture texture;
    sf::Sprite sprite;
public:
    ConsumableView(const std::shared_ptr<Camera> &camera, float worldX, float worldY, const sf::Texture &texture);

public:
    bool onConsumed() override;
    void draw(sf::RenderTarget &target) override;
public:
    bool isConsumed() const;
};



#endif //PACMANSFML_CONSUMABLEVIEW_H
