#include "UIButton.h"

#include <iostream>

#include "SFML/Graphics/RenderTarget.hpp"

UIButton::UIButton(std::function<void()> onClick)
{
    this->onClick = onClick;
    
    mainFont = sf::Font("Assets/ARIAL.TTF");
    buttonText = sf::Text(mainFont, "Return to Main Screen", 24);
    buttonText.setPosition({10.f, 5.f});
    buttonText.setFillColor(sf::Color::Black);
    
    buttonShape = sf::RectangleShape(sf::Vector2f(buttonText.getLocalBounds().size.x + 15.f, buttonText.getLocalBounds().size.y + 20.f));
    buttonShape.setPosition({2.5f, 2.5f});
    buttonShape.setFillColor(sf::Color::White);
    buttonShape.setOutlineColor(sf::Color::Black);
    buttonShape.setOutlineThickness(2.f);
}

void UIButton::handleEvents(const sf::Event& event)
{
    if (const auto* buttonClicked = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (buttonShape.getGlobalBounds().contains(sf::Vector2f(buttonClicked->position.x, buttonClicked->position.y)))
        {
            onClick();
        }
       
    }
}

void UIButton::render(sf::RenderTarget& target)
{
    target.draw(buttonShape);
    target.draw(buttonText);
}

void UIButton::moveToPosition(sf::Vector2f position)
{
    buttonText.setPosition(buttonText.getPosition() + position);
    buttonShape.setPosition(buttonShape.getPosition() + position);
}

sf::FloatRect UIButton::getLocalBounds() const
{
    return buttonShape.getLocalBounds();
}
