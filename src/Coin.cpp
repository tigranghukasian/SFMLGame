#include "Coin.h"

#include "BoxCollisionComponent.h"

Coin::Coin(sf::Vector2f position, const float tileSize) : TileObject(position, tileSize)
{
    isTrigger = true;
    texture = sf::Texture("Assets/Coin.png");
    sprite = sf::Sprite(texture);
    sprite.setScale(sf::Vector2f(32.f/256.f, 32.f/256.f));
    sprite.setPosition(position);
    collisionComponent = std::make_unique<BoxCollisionComponent>(sprite);
}
