#pragma once
#include "Scene.h"
#include "Player.h"
#include "Tile.h"
#include "SFML/Window/Window.hpp"

class LevelScene : public Scene
{
    //variables
private:
    Player* player;
   
private:
    sf::View camera;
    sf::Window* currentWindow;
    std::vector<std::unique_ptr<Tile>> tiles;
    
    int mapWidth;
    int mapHeight;
    
    float tileSize = 32;
    
public:
    std::string levelDataName;
    
    //constdest
public:
    LevelScene(sf::Window* window);
    
    ~LevelScene();
    //functions
    
    const std::vector<std::unique_ptr<Tile>>& getAllTiles() const;
    
private: 
    void initPlayer();
    void initMap();
    void render(sf::RenderTarget& target) override;
    void handleEvents(const sf::Event& event) override;
    void update(sf::Time deltaTime) override;
};
