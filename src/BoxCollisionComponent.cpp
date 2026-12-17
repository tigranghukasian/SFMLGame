#include "BoxCollisionComponent.h"

#include <iostream>

BoxCollisionComponent::BoxCollisionComponent(sf::Sprite sprite) 
{
    bounds = sprite.getGlobalBounds();
    
    const float margin = 1.f;
    bounds.position += sf::Vector2f(margin, margin);
    bounds.size -= sf::Vector2f(margin * 2.f, margin * 2.f);

}
std::optional<sf::Vector2f> BoxCollisionComponent::getOverlap(sf::FloatRect rect)
{
    const auto intersection = rect.findIntersection(bounds);
    if (!intersection)
        return std::nullopt;                     

    const sf::Vector2f rectCenter = rect.getCenter();
    const sf::Vector2f boxCenter  = bounds.getCenter();


    if (intersection->size.x < intersection->size.y)
    {
        const float dir = (rectCenter.x < boxCenter.x) ? -1.f : 1.f; 
        return sf::Vector2f(dir * intersection->size.x, 0.f);
    }

    const float dir = (rectCenter.y < boxCenter.y) ? -1.f : 1.f;       
    return sf::Vector2f(0.f, dir * intersection->size.y);
}

void BoxCollisionComponent::refresh(sf::Sprite* sprite)
{
    bounds = sprite->getGlobalBounds();
    
    const float margin = 1.f;
    bounds.position += sf::Vector2f(margin, margin);
    bounds.size -= sf::Vector2f(margin * 2.f, margin * 2.f);
}

sf::FloatRect BoxCollisionComponent::getGlobalBounds()
{
    return bounds;
}
