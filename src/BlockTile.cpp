#include "BlockTile.h"

BlockTile::BlockTile(const float x, const float y) : Tile(x,y)
{
    texture = sf::Texture("Assets/Block.png");
    sprite = sf::Sprite(texture);
    sprite.setScale(sf::Vector2f(32.f/256.f, 32.f/256.f));
}
