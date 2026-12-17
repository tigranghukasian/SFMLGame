#include "Block.h"

#include <iostream>
#include <string>

#include "BoxCollisionComponent.h"

Block::Block(int levelId, sf::Vector2f position, const float tileSize) : TileObject(position, tileSize)
{
    texture = sf::Texture("Assets/Block" + std::to_string(levelId) + ".png");
    sprite = sf::Sprite(texture);
    sprite.setScale(sf::Vector2f(tileSize/256.f, tileSize/256.f));
    sprite.setPosition(position);
    
    collisionComponent = std::make_unique<BoxCollisionComponent>(sprite);
}
