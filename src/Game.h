#pragma once
#include "SFML/Graphics/RenderWindow.hpp"

#include "Scene.h"

class Scene;

class Game
{
    
//Variables
    
private: 
    sf::RenderWindow window;
    sf::VideoMode videoMode;
    std::unique_ptr<Scene> currentScene;
    
//constdest
    
public:
    Game();
    ~Game();
    
//Functions
    
public:
    void initializeWindow();

    
    void update(sf::Time deltaTime);
    
    void render();
    
    void pollEvents();
    
    bool isRunning();
    
    void initializeFirstScene();
   
    
};
