#include "Enemy.h"

#include "BoxCollisionComponent.h"

Enemy::Enemy(LevelScene* currentLevelScene, sf::Vector2f position, const float tileSize) : TileObject(position, tileSize)
{
    this->currentLevelScene = currentLevelScene;
    direction = std::rand() % 2 ? -1 : 1;
    texture = sf::Texture("Assets/Enemy.png");
    sprite = sf::Sprite(texture);
    sprite.setScale(sf::Vector2f(tileSize/256.f, tileSize/256.f));
    sprite.setPosition(position);
    collisionComponent = std::make_unique<BoxCollisionComponent>(sprite);
    isTrigger = true;
}

void Enemy::update(sf::Time deltaTime)
{
    const sf::FloatRect globalBounds = sprite.getGlobalBounds();
    auto& tiles = currentLevelScene->getAllTiles();
    sprite.move(sf::Vector2f(direction * deltaTime.asSeconds() * 200.f, 0));
    for (auto& tile : tiles)
    {
        const float scalar = 0.5f;
        if (!tile) 
            continue;
        if (tile->isTrigger) 
            continue;
        
        if (const auto push = tile->getCollisionComponentOverlap(
            sf::FloatRect(sf::Vector2f(sprite.getPosition().x, sprite.getPosition().y - 10.f),
            sf::Vector2f(globalBounds.size.x, globalBounds.size.y))))
        {
            if (std::abs(push->x) <= std::abs(push->y))
                continue;
            
            sprite.move(sf::Vector2f(push->x, 0));
            direction *= -1;
            break;
        }
    }
    if (collisionComponent)
        collisionComponent->get()->refresh(&sprite);
    
}
