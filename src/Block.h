#pragma once
#include "TileObject.h"

class Block : public TileObject
{
public:
    Block(int levelId, sf::Vector2f position, const float tileSize);
};
