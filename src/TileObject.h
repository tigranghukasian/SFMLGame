#pragma once
#include "CollisionComponent.h"
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Texture.hpp"
#include "SFML/System/Time.hpp"


class TileObject
{
    
//Variables 
protected:
    
    sf::Texture texture;
    sf::Sprite sprite = sf::Sprite(texture);
    
    float tileSize;
    std::optional<std::unique_ptr<CollisionComponent>> collisionComponent;
    
public:
    bool destroyed = false;
    bool isTrigger;
//constdest
public:
    TileObject(sf::Vector2f position, const float tileSize);
    
//functions
public: 
    void setPosition(sf::Vector2f position);
    virtual void render(sf::RenderTarget& target);
    virtual sf::FloatRect getBounds();
    virtual std::optional<sf::Vector2f> getCollisionComponentOverlap(sf::FloatRect rect);
    virtual void update(sf::Time deltaTime);
};
