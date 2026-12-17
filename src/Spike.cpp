#include "Spike.h"

#include <iostream>

#include "TriangleCollisionComponent.h"
#include "SFML/Graphics/RenderTarget.hpp"

Spike::Spike(sf::Vector2f position, const float tileSize) : TileObject(position, tileSize)
{
    texture = sf::Texture("Assets/Spike.png");
    sprite = sf::Sprite(texture);
    sprite.setScale(sf::Vector2f(tileSize/256.f, tileSize/256.f));
    sprite.setPosition(position);
    collisionComponent = std::make_unique<TriangleCollisionComponent>(sprite);
    
}


void Spike::initializeCustomBounds()
{
    
}

void Spike::render(sf::RenderTarget& target)
{
    TileObject::render(target);
    // if (auto* triangle = dynamic_cast<TriangleCollisionComponent*>(collisionComponent.get()))
    //     target.draw(triangle->shape);
}
