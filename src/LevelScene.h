#pragma once
#include "Game.h"
#include "Scene.h"
#include "Player.h"
#include "TileObject.h"
#include "UIButton.h"
#include "SFML/Window/Window.hpp"

class LevelScene : public Scene
{
    //variables
private:
    Player* player;
    Game* game;
   
private:
    sf::View camera;
    sf::Window* currentWindow;
    std::vector<std::unique_ptr<TileObject>> tiles;
    PlayerData* playerData;
    
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite = sf::Sprite(backgroundTexture);
    
    int mapWidth;
    int mapHeight;
    int levelId;
    
    float tileSize = 32;
    
    bool isDied = false;
    bool isWon = false;
    
    sf::Font mainFont;
    sf::Text healthText{mainFont, "Health 3", 24};
    sf::Text endGameText{mainFont, "You Died!", 64};
    
    std::unique_ptr<UIButton> returnToMenuButton;
    
public:
    
    
    //constdest
public:
    LevelScene(Game* game, PlayerData& playerData,sf::Window* window, int levelId);
    
    ~LevelScene();
    //functions
    
    const std::vector<std::unique_ptr<TileObject>>& getAllTiles() const;
    
private: 
    void initUI();
    void initPlayer();
    void initMap();
    void render(sf::RenderTarget& target) override;
    void handleEvents(const sf::Event& event) override;
    void update(sf::Time deltaTime) override;
    void updateMap();
    
public:
    void loseScreen();
    void winScreen();
    PlayerData* getPlayerData();
    bool isPointUnderMap(sf::Vector2f point);
};
