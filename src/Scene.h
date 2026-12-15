#pragma once
#include "SFML/Graphics/RenderTarget.hpp"
#include "SFML/System/Time.hpp"
#include "SFML/Window/Event.hpp"

class Scene
{
    //variables
    
    //constdest
    
    //functions

public:
    virtual void update(sf::Time deltaTime);
    virtual void render(sf::RenderTarget& target);
    virtual void handleEvents(const sf::Event& event);
};
