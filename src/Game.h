#pragma once
#include "PlayerData.h"
#include "SFML/Graphics/RenderWindow.hpp"

#include "Scene.h"
#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/Text.hpp"

class Scene;

class Game
{
    
//Variables
    
private: 
    sf::RenderWindow window;
    sf::VideoMode videoMode;
    std::unique_ptr<Scene> currentScene;
    
    std::unique_ptr<PlayerData> playerData;
    
    sf::Font mainFont;
    sf::Text coinText{mainFont, "Coin 0", 24};
    
//constdest
    
public:
    Game();
    ~Game();
    
//Functions
    
public:
    void initializeWindow();
    
    void initializeData();

    
    void update(sf::Time deltaTime);
    
    void render();
    
    void pollEvents();
    
    bool isRunning();
    
    void goToSelectorScreen();
    
    void goToLevelScene(int levelId);
    
    
   
    
};
