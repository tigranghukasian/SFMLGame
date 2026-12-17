#include "Player.h"
#include "LevelScene.h"

#include <iostream>

#include "Coin.h"
#include "Enemy.h"
#include "Finish.h"
#include "Heart.h"
#include "Spike.h"
#include "SFML/Graphics/RenderTarget.hpp"

Player::Player(LevelScene* scene): texture("Assets/Player.png"), sprite(texture)
{
    currentLevelScene = scene;
    sprite.setScale(sf::Vector2f(32.f/256.f, 32.f/256.f));
    initPhysics();
    damageCountdown = Countdown(0.5f);
}

void Player::initPhysics()
{
    velocityMax = 250.f;
    acceleration = 1500.f;
    drag = 10.f;
    velocityMin = 5.f;
    jumpAcceleration = 650.f;
    gravity = 1500.f;
    maxFallSpeed = 1000.f;
}

void Player::move(const float normalizedX, const float normalizedY)
{

    //Acceleration
    velocity.x += normalizedX * acceleration * deltaTime;
    if (isGrounded)
    {
        velocity.y -= normalizedY * jumpAcceleration;
        isGrounded = false;
    }
    
    
    //Limit Velocity
    if (std::abs(velocity.x) > velocityMax)
    {
        velocity.x = velocityMax * ((velocity.x < 0.f)? -1.f: 1.f);
    }
}

sf::Vector2f Player::getPosition() const
{
    return sprite.getPosition();
}

void Player::setPosition(const sf::Vector2f& position)
{
    sprite.setPosition(position);
}

void Player::updatePhysics()
{
    

    //Gravity
    velocity.y += gravity * deltaTime;
    if (velocity.y > maxFallSpeed)
    {
        velocity.y = maxFallSpeed;
    }
       
    
    //std::cout << velocity.x << " : " << velocity.y << std::endl;
    //Decelaration
    if (moveInput.x == 0.f)
    {
        velocity.x -= velocity.x * drag * deltaTime;
        if (std::abs(velocity.x) < velocityMin)
        {
            velocity.x = 0.f;
        }
            
    }
    
    
    //Limit Deceleration
    if (std::abs(velocity.x) < velocityMin)
    {
        velocity.x = 0.f;
    }
    if (std::abs(velocity.y) < velocityMin)
    {
        velocity.y = 0.f;
    }
    //std::cout << velocity.x << " : " << velocity.y << std::endl;
    moveInput = sf::Vector2f(0,0);
    
    //COLLISION
    
    auto& tiles = currentLevelScene->getAllTiles();
    //Horizontal
    
    sprite.move(sf::Vector2f(velocity.x * deltaTime, 0.f));
    for (auto& tile : tiles)
    {
        if (!tile) 
            continue;
       
        
        if (const auto push = tile->getCollisionComponentOverlap(sprite.getGlobalBounds()))
        {
            checkCollisionCustomAction(tile.get());
            
             
            if (tile->isTrigger == true) 
                continue;
            
            if (std::abs(push->x) <= std::abs(push->y))
                continue;
            sprite.move(*push);
            if (push->x * velocity.x < 0.f)
            {
                velocity.x = 0.f;
            }
        }
    }
    isGrounded = false;
    //Vertical
    sprite.move(sf::Vector2f(0.f, velocity.y * deltaTime));
    for (auto& tile : tiles)
    {
        if (!tile) 
            continue;
        
        
        if (const auto push = tile->getCollisionComponentOverlap(sprite.getGlobalBounds()))
        {
            checkCollisionCustomAction(tile.get());
            if (tile->isTrigger == true) 
                continue;
            
            if (std::abs(push->y) < std::abs(push->x))
                continue;
            
            sprite.move(*push);
            if (push->y * velocity.y < 0.f)
            {
                velocity.y = 0.f;
            }
            if (push->y < 0.f)
            {
                isGrounded = true;
                velocity.y = 0.f;
            }
            else if (push->y > 0.f)            // pushed down: hit a ceiling
            {
                if (velocity.y < 0.f)
                    velocity.y = 0.f;
            }
        }
    }
   
}

void Player::checkCollisionCustomAction(TileObject* tileObject)
{
    if (tileObject && tileObject->destroyed == true)
    {
        return;
    }
    if (dynamic_cast<Spike*>(tileObject) && damageCountdown.isFinished())
    {
        damageCountdown.Finish();
        updateHealth(-1);
        //std::cout << "Damage" << std::endl;
    }
    if (dynamic_cast<Coin*>(tileObject))
    {
        //Delete tileObject
        tileObject->destroyed = true;
        currentLevelScene->getPlayerData()->coins++;
    }
    if (dynamic_cast<Enemy*>(tileObject) && damageCountdown.isFinished())
    {
        damageCountdown.Finish();
        updateHealth(-1);
        //std::cout << "Damage" << std::endl;
    }
    if (dynamic_cast<Heart*>(tileObject))
    {
        if (health + 1 <= maxHealth)
        {
            tileObject->destroyed = true;
            updateHealth(1);
        }
        
    }
    if (dynamic_cast<Finish*>(tileObject))
    {
        currentLevelScene->winScreen();
        
    }
}

int Player::getHealth() const
{
    return health;
}

int Player::getMaxHealth() const
{
    return maxHealth;
}

void Player::updateHealth(int changeAmount)
{
    health += changeAmount;
    if (changeAmount <= 0)
    {
        sprite.setColor(sf::Color::Red);
    }
    if (health <= 0)
    {
        health = 0;
        //Lose Screen
        currentLevelScene->loseScreen();
    }
    if (health > maxHealth)
    {
        health = maxHealth;
    }
}


void Player::update(sf::Time deltaTime)
{
    this->deltaTime = deltaTime.asSeconds();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A))
        moveInput.x += -1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D))
        moveInput.x += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Space) || sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::W))
        moveInput.y = 1.f;
    
    updateMovement();
    updatePhysics();
    damageCountdown.update(deltaTime.asSeconds());
    
    if (currentLevelScene->isPointUnderMap(sprite.getPosition()))
    {
        updateHealth(-10);
    }
    if (damageCountdown.isFinished())
    {
        sprite.setColor(sf::Color::White);
    }
    //std::cout << sprite.getPosition().x << " : " << sprite.getPosition().y << std::endl;
}

void Player::render(sf::RenderTarget& target)
{
    target.draw(sprite);
}

void Player::handleEvents(const sf::Event& event)
{
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        
    }
    
}

void Player::updateMovement()
{
    move(moveInput.x, moveInput.y);
}