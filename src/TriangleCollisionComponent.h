#pragma once
#include "CollisionComponent.h"
#include "SFML/Graphics/ConvexShape.hpp"
#include "SFML/Graphics/Sprite.hpp"



class TriangleCollisionComponent : public CollisionComponent
{
    //variables
public:
    sf::ConvexShape shape;
   
    //constdest
public:
    TriangleCollisionComponent(sf::Sprite sprite);
    
    //functions
public:
    std::optional<sf::Vector2f> getOverlap(sf::FloatRect rect) override;
    void refresh(sf::Sprite* sprite) override;
    sf::FloatRect getGlobalBounds() override;
    
private: 
   // bool pointInTriangle(sf::Vector2f p, sf::Vector2f a, sf::Vector2f b, sf::Vector2f c);
    static float getShadowSmallestOverlap(std::vector<sf::Vector2f> shapeAPoints,std::vector<sf::Vector2f> shapeBPoints , sf::Vector2f perpendicular);
};
