#pragma once
#include "CollisionComponent.h"
#include "SFML/Graphics/Rect.hpp"
#include "SFML/Graphics/Sprite.hpp"

class BoxCollisionComponent : public CollisionComponent
{
    //Variables
private:
   sf::FloatRect bounds;
public:
    BoxCollisionComponent(sf::Sprite sprite);
    
    //functions
    std::optional<sf::Vector2f> getOverlap(sf::FloatRect rect) override;
    void refresh(sf::Sprite* sprite) override;
    sf::FloatRect getGlobalBounds() override;
};
