#pragma once
#include "TileObject.h"

#include "LevelScene.h"

class Enemy : public TileObject
{
    //variables
private:
    float direction = 1;
    LevelScene* currentLevelScene = nullptr;
public:
    Enemy(LevelScene* currentLevelScene, sf::Vector2f position, const float tileSize);
    void update(sf::Time deltaTime) override;
};
