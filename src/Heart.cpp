#include "Heart.h"

#include "BoxCollisionComponent.h"

Heart::Heart(sf::Vector2f position, const float tileSize): TileObject(position, tileSize)
{
    texture = sf::Texture("Assets/Heart.png");
    sprite = sf::Sprite(texture);
    sprite.setScale(sf::Vector2f(tileSize/256.f, tileSize/256.f));
    sprite.setPosition(position);
    
    collisionComponent = std::make_unique<BoxCollisionComponent>(sprite);
    isTrigger = true;
}
