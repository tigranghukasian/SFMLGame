#pragma once
#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/Text.hpp"
#include "SFML/Window/Event.hpp"

class UIButton
{
//Variables
    sf::RectangleShape buttonShape;
    sf::Font mainFont;
    sf::Text buttonText{mainFont, "Return to Menu", 24};
    std::function<void()> onClick;
    
//constdest
public:
    UIButton(std::function<void()> onClick);
    void handleEvents(const sf::Event& event);
    void render(sf::RenderTarget& target);
    void moveToPosition(sf::Vector2f position);
    sf::FloatRect getLocalBounds() const;
};
