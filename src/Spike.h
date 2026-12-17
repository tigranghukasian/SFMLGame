#pragma once
#include "TileObject.h"
#include "SFML/Graphics/ConvexShape.hpp"

class Spike : public TileObject
{
    //Variables
    
    //constdest
public:
    Spike(sf::Vector2f position, const float tileSize);
    
    void initializeCustomBounds();
    void render(sf::RenderTarget& target) override;
};
