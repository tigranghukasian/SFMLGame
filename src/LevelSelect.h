#pragma once
#include <functional>

#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Texture.hpp"

namespace sf
{
    class Event;
}

class LevelSelect
{
    //variables
    
private:
    sf::Texture texture;
    sf::Sprite sprite = sf::Sprite(texture);
    std::function<void()> onClick;
    
    bool isUnlocked = false;
    
    //constdest
public:
    LevelSelect(int levelId, int unlockedLevel,std::function<void()>);
    
    //functions
    
    void setPosition(sf::Vector2f position);
    void render(sf::RenderTarget& target);
    void handleEvents(const sf::Event& event);
};
