#include "Tile.h"

#include "SFML/Graphics/RenderTarget.hpp"

Tile::Tile(const float x, const float y) 
{
    this->x = x;
    this->y = y;
    
}

void Tile::setPosition(sf::Vector2f position)
{
    sprite.setPosition(sf::Vector2f(position.x,position.y));
    
}

void Tile::render(sf::RenderTarget& target)
{
    target.draw(sprite);
}

sf::FloatRect Tile::getBounds()
{
    return sprite.getGlobalBounds();
}

