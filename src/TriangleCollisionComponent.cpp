#include "TriangleCollisionComponent.h"

#include <algorithm>
#include <iostream>

TriangleCollisionComponent::TriangleCollisionComponent(sf::Sprite sprite)
{
    shape = sf::ConvexShape(3);
    shape.setPoint(0, sf::Vector2f(0,
        sprite.getLocalBounds().size.y * sprite.getScale().y));
    shape.setPoint(1, sf::Vector2f(sprite.getLocalBounds().size.x * sprite.getScale().x / 2.f,
        0));
    shape.setPoint(2, sf::Vector2f(sprite.getLocalBounds().size.x * sprite.getScale().x,
        sprite.getLocalBounds().size.y * sprite.getScale().y));
    shape.setFillColor(sf::Color::Black);
    shape.setPosition(sprite.getPosition());
}

std::optional<sf::Vector2f> TriangleCollisionComponent::getOverlap(sf::FloatRect rect)
{
    const sf::Transform& transform = shape.getTransform();
    sf::Vector2f trianglePointA = transform.transformPoint(shape.getPoint(0));
    sf::Vector2f trianglePointB = transform.transformPoint(shape.getPoint(1));
    sf::Vector2f trianglePointC = transform.transformPoint(shape.getPoint(2));
    
    
    sf::Vector2f rectPointA = rect.position;
    sf::Vector2f rectPointB = sf::Vector2f(rect.position.x + rect.size.x, rect.position.y);
    sf::Vector2f rectPointC = sf::Vector2f(rect.position.x + rect.size.x, rect.position.y + rect.size.y);
    sf::Vector2f rectPointD = sf::Vector2f(rect.position.x, rect.position.y + rect.size.y);               

    std::vector<sf::Vector2f> trianglePoints = {trianglePointA, trianglePointB, trianglePointC};
    std::vector<sf::Vector2f> rectPoints = {rectPointA, rectPointB, rectPointC, rectPointD};

    std::vector<sf::Vector2f> axes = { 
        (trianglePointB - trianglePointA).perpendicular().normalized(),
        (trianglePointC - trianglePointB).perpendicular().normalized(),
        (trianglePointC - trianglePointA).perpendicular().normalized(),
        sf::Vector2f(1.f, 0.f),
        sf::Vector2f(0.f, 1.f)
    };

    float smallestOverlap = std::numeric_limits<float>::max();
    sf::Vector2f bestAxis;
    for (const auto& ax : axes)
    {
        const float overlap = getShadowSmallestOverlap(trianglePoints, rectPoints, ax);

        if (overlap <= 0.f)
        {
            return std::nullopt;
        }
        if (overlap < smallestOverlap)
        {
            smallestOverlap = overlap;
            bestAxis = ax;
        }
    }

    const sf::Vector2f triangleCenter = (trianglePoints[0] + trianglePoints[1] + trianglePoints[2]) / 3.f;
    const sf::Vector2f towardRect = rect.getCenter() - triangleCenter;
    if (towardRect.dot(bestAxis) < 0.f)
        bestAxis = -bestAxis;
    
    return bestAxis * smallestOverlap;
}

void TriangleCollisionComponent::refresh(sf::Sprite* sprite)
{
    //Not implemented
}

sf::FloatRect TriangleCollisionComponent::getGlobalBounds()
{
    //Temp implementation
    return sf::FloatRect(shape.getGlobalBounds().position, shape.getGlobalBounds().size);
}

float TriangleCollisionComponent::getShadowSmallestOverlap(std::vector<sf::Vector2f> shapeAPoints, std::vector<sf::Vector2f> shapeBPoints, sf::Vector2f perpendicular)
{
    float shapeADotMin = std::numeric_limits<float>::max();
    float shapeADotMax = std::numeric_limits<float>::lowest();
    for (auto& point : shapeAPoints)
    {
        float dot = point.dot(perpendicular);
        shapeADotMin = std::min(dot, shapeADotMin);
        shapeADotMax = std::max(dot, shapeADotMax);
    }

    float shapeBDotMin = std::numeric_limits<float>::max();
    float shapeBDotMax = std::numeric_limits<float>::lowest();
    for (auto& point : shapeBPoints)
    {
        float dot = point.dot(perpendicular);
        shapeBDotMin = std::min(dot, shapeBDotMin);
        shapeBDotMax = std::max(dot, shapeBDotMax);
    }

    float biggerMin = std::max(shapeADotMin, shapeBDotMin);
    float smallerMax = std::min(shapeADotMax, shapeBDotMax);

    return smallerMax - biggerMin;
}

//Point in triangle function (NOT used ultimately

// bool TriangleCollisionComponent::pointInTriangle(sf::Vector2f p, sf::Vector2f a, sf::Vector2f b,
//     sf::Vector2f c)
// {
//     float cp1 = (b-a).cross(p-a);
//     float cp2 = (b-a).cross(c-a);
//     bool result1 = (cp1 * cp2) > 0;
//     float cp3 = (c-a).cross(p-c);
//     float cp4 = (c-a).cross(b-a);
//     bool result2 = (cp1 * cp2) > 0;
//     float cp5 = (c-b).cross(p-b);
//     float cp6 = (c-b).cross(a-b);
//     bool result3 = (cp1 * cp2) >= 0;
//     
//     return result1 && result2 && result3;
// }

