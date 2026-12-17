#pragma once
#include "SFML/Graphics/Rect.hpp"
#include "SFML/Graphics/Sprite.hpp"

class CollisionComponent
{
    //Variables 
    
    
    //Constructors
public:
    
    //Functions
public:
    virtual std::optional<sf::Vector2f> getOverlap(sf::FloatRect rect) = 0;
    virtual void refresh(sf::Sprite* sprite) = 0;
    virtual sf::FloatRect getGlobalBounds() = 0;
};
