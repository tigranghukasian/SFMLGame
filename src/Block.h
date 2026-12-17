#pragma once
#include "TileObject.h"

class Block : public TileObject
{
public:
    Block(sf::Vector2f position, const float tileSize);
};
