#include "Player.h"
#include "LevelScene.h"

#include <iostream>

#include "SFML/Graphics/RenderTarget.hpp"

Player::Player(LevelScene* scene): texture("Assets/Player.png"), sprite(texture)
{
    currentLevelScene = scene;
    sprite.setScale(sf::Vector2f(32.f/256.f, 32.f/256.f));
    initPhysics();
}

void Player::initPhysics()
{
    velocityMax = 250.f;
    acceleration = 1500.f;
    drag = 10.f;
    velocityMin = 5.f;
    jumpAcceleration = 550.f;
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
       
    
    std::cout << velocity.x << " : " << velocity.y << std::endl;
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
        if (const auto overlap = sprite.getGlobalBounds().findIntersection(tile->getBounds()))
        {
            if (velocity.x > 0.f)
            {
                sprite.move(sf::Vector2f(-overlap->size.x,0));
            }
            else if (velocity.x < 0.f)
            {
                sprite.move(sf::Vector2f(overlap->size.x,0));
            }
            velocity.x = 0;
        }
    }
    isGrounded = false;
    //Vertical
    sprite.move(sf::Vector2f(0.f, velocity.y * deltaTime));
    for (auto& tile : tiles)
    {
        if (!tile) 
            continue;
        if (const auto overlap = sprite.getGlobalBounds().findIntersection(tile->getBounds()))
        {
            if (velocity.y > 0.f)
            {
                isGrounded = true;
                sprite.move(sf::Vector2f(0, -overlap->size.y ));
            }
            else if (velocity.y < 0.f)
            {
                sprite.move(sf::Vector2f(0, overlap->size.y));
            }
            velocity.y = 0;
        }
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