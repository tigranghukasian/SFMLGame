#pragma once
#include "TileObject.h"

class Coin : public TileObject
{
public:
    Coin(sf::Vector2f position, const float tileSize);
};
