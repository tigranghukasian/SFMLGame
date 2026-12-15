#include "Game.h"

#include <iostream>

#include "LevelScene.h"
#include "SelectorScene.h"


void Game::initializeWindow()
{
    videoMode = sf::VideoMode({640, 480});
    window = sf::RenderWindow(videoMode, "SFML Game");
    window.setFramerateLimit(60);
}

void Game::initializeFirstScene()
{
    currentScene = std::make_unique<LevelScene>(&window);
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
