#include "Game.h"

#include <iostream>

#include "LevelScene.h"
#include "PlayerData.h"
#include "SelectorScene.h"



void Game::initializeWindow()
{
    mainFont = sf::Font("Assets/ARIAL.TTF");
    videoMode = sf::VideoMode({1200, 900});
    window = sf::RenderWindow(videoMode, "SFML Game", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(250);
    
    
}

void Game::initializeData()
{
    playerData = std::make_unique<PlayerData>();
    coinText = sf::Text(mainFont, "Coin " + std::to_string(playerData.get()->coins), 48);
    coinText.setPosition({15.f, 15.f});
    coinText.setFillColor(sf::Color::Yellow);
    coinText.setOutlineColor(sf::Color::Black);
    coinText.setOutlineThickness(2.f);
}

void Game::goToSelectorScreen()
{
    //currentScene = std::make_unique<LevelScene>(this, *playerData, &window, 0);
    currentScene = std::make_unique<SelectorScene>(this, *playerData, &window);
}

void Game::goToLevelScene(int levelId)
{
   
    currentScene = std::make_unique<LevelScene>(this, *playerData, &window, levelId);
}

void Game::update(sf::Time deltaTime)
{
    currentScene->update(deltaTime);
}

void Game::render()
{
    window.clear(sf::Color::White);
    
    //Render Scnee
    
    currentScene->render(window);
    
    window.setView(window.getDefaultView());
    if (playerData) 
        coinText.setString("Coin " + std::to_string(playerData->coins));
    window.draw(coinText);
    
    window.display();
}

void Game::pollEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        // Close window: exit
        if (event->is<sf::Event::Closed>())
            window.close();
        else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
            {
                window.close();
            }
        }
        currentScene->handleEvents(*event);
    }
}

bool Game::isRunning()
{
    return window.isOpen();
}

Game::Game()
{
    
}

Game::~Game() = default;
