#include "LevelSelect.h"

#include <string>

#include "SFML/Graphics/RenderTarget.hpp"
#include "SFML/Window/Event.hpp"

LevelSelect::LevelSelect(int levelId,int unlockedLevel, std::function<void()> onClick)
{
    this->onClick = onClick;
    texture = sf::Texture("Assets/level" + std::to_string(levelId) + ".png");
    sprite = sf::Sprite(texture);
    isUnlocked = levelId <= unlockedLevel;
    if (!isUnlocked)
    {
        sprite.setColor(sf::Color::Black);
    }
    
}

void LevelSelect::setPosition(sf::Vector2f position)
{
    sprite.setPosition(position);
}

void LevelSelect::render(sf::RenderTarget& target)
{
    target.draw(sprite);
}

void LevelSelect::handleEvents(const sf::Event& event)
{
    
    if (!isUnlocked)
        return;
    if (const auto* buttonClicked = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (sprite.getGlobalBounds().contains(sf::Vector2f(buttonClicked->position.x, buttonClicked->position.y)))
        {
            onClick();
        }
       
    }
}
