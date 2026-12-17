#pragma once

#include "Countdown.h"
#include "TileObject.h"
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Texture.hpp"
#include "SFML/System/Time.hpp"
#include "SFML/Window/Event.hpp"

class LevelScene;

class Player
{
    //variables
    
private:\
    LevelScene* currentLevelScene;
    
    sf::Texture texture;
    sf::Sprite sprite = sf::Sprite(texture);
    
    Countdown damageCountdown;
    
    sf::Vector2f moveInput;
    sf::Vector2f velocity;
    float acceleration;
    float jumpAcceleration;
    float velocityMax;
    float velocityMin;
    float drag;
    float gravity;
    float maxFallSpeed;
    
    float deltaTime;
    bool isGrounded;
    
    float health = 3;
    float maxHealth = 3;
    
    //constdest
public:
    Player(LevelScene* scene);
    
    //functions

private: 
    void initPhysics();
    
public:
    
    void move(const float normalizedX, const float normalizedY);
    sf::Vector2f getPosition() const;
    void setPosition(const sf::Vector2f& position);
    void update(sf::Time deltaTime);
    void render(sf::RenderTarget& target);
    void handleEvents(const sf::Event& event);
    void updateMovement();
    void updatePhysics();
    void checkCollisionCustomAction(TileObject* tileObject);
    int getHealth() const;
    int getMaxHealth() const;
    void updateHealth(int changeAmount);
};

