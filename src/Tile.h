#pragma once
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Texture.hpp"

class Tile
{
    
//Variables 
protected:
    
    sf::Texture texture;
    sf::Sprite sprite = sf::Sprite(texture);
    
    int x;
    int y;
//constdest
public:
    Tile(const float x, const float y);
    
//functions
public: 
    void setPosition(sf::Vector2f position);
    void render(sf::RenderTarget& target);
    sf::FloatRect getBounds();
};
