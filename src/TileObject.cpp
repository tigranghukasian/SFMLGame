#include "TileObject.h"

#include "SFML/Graphics/RenderTarget.hpp"

TileObject::TileObject(sf::Vector2f position, const float tileSize) 
{
    isTrigger = false;
    this->tileSize = tileSize;
}

void TileObject::setPosition(sf::Vector2f position)
{
    sprite.setPosition(sf::Vector2f(position.x,position.y));
    
}

void TileObject::render(sf::RenderTarget& target)
{
    target.draw(sprite);
}

sf::FloatRect TileObject::getBounds()
{
    return sprite.getGlobalBounds();
}

std::optional<sf::Vector2f> TileObject::getCollisionComponentOverlap(sf::FloatRect rect)
{
    if (!collisionComponent)
        return std::nullopt;

    return collisionComponent->get()->getOverlap(rect);
}

void TileObject::update(sf::Time deltaTime)
{
    if (collisionComponent)
        collisionComponent->get()->refresh(&sprite);
    
}

