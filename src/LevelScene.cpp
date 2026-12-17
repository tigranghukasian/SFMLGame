#include "LevelScene.h"

#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

#include "TileObject.h"
#include "Block.h"
#include "Coin.h"
#include "Enemy.h"
#include "Finish.h"
#include "Heart.h"
#include "Spike.h"
#include "SFML/Graphics/Text.hpp"


LevelScene::LevelScene(Game* game, PlayerData& playerData, sf::Window* window, int levelId) 
{
    
    this->game = game;
    this->levelId = levelId;
   
    mainFont = sf::Font("Assets/ARIAL.TTF");
    this->playerData = &playerData;
    backgroundTexture = sf::Texture("Assets/Background" + std::to_string(levelId) + ".png");
    backgroundSprite = sf::Sprite(backgroundTexture);
    currentWindow = window;
    camera.setSize({640, 480});
    initPlayer();
    initUI();
    initMap();
    
    
}

LevelScene::~LevelScene()
{
    delete player;
}

const std::vector<std::unique_ptr<TileObject>>& LevelScene::getAllTiles() const
{
    return tiles;
}

void LevelScene::initUI()
{
    healthText = sf::Text(mainFont, "Health " + std::to_string(player->getHealth()), 48);
    healthText.setPosition({15.f, 70.f});
    healthText.setFillColor(sf::Color::Green);
    healthText.setOutlineColor(sf::Color::Black);
    healthText.setOutlineThickness(2.f);
    
    endGameText = sf::Text(mainFont, "You Died!", 64);
    endGameText.setPosition({currentWindow->getSize().x / 2.f - endGameText.getGlobalBounds().size.x /2.f, 
        currentWindow->getSize().y / 2.f - endGameText.getGlobalBounds().size.y /2.f});
    endGameText.setFillColor(sf::Color::Red);
    endGameText.setOutlineColor(sf::Color::Black);
    endGameText.setOutlineThickness(4.f);
    
    returnToMenuButton = std::make_unique<UIButton>([this]() { game->goToSelectorScreen(); });
    returnToMenuButton->moveToPosition(sf::Vector2f(currentWindow->getSize().x / 2.f - returnToMenuButton->getLocalBounds().size.x /2.f, 
        currentWindow->getSize().y / 2.f - returnToMenuButton->getLocalBounds().size.y /2.f + 150.f));
    
}


void LevelScene::initPlayer()
{
    player = new Player(this);
    player->setPosition(sf::Vector2f(32,0));
}

void LevelScene::initMap()
{
    std::ifstream f("Assets/MapData/Level"  + std::to_string(levelId) + ".json");
    nlohmann::json mapData = nlohmann::json::parse(f);
    mapWidth = mapData.at("width");
    mapHeight = mapData.at("height");
    const auto& data = mapData.at("layers").at(0).at("data");
    tileSize = mapData.at("tilewidth");
    
    for (int x = 0; x < mapWidth; ++x)
    {
        for (int y = 0; y < mapHeight; ++y)
        {
            //std::cout << data.at(x * mapHeight + y) << std::endl;
            const int tileId = data.at(y * mapWidth + x).get<int>();
            sf::Vector2f position(x * 32.f, y * 32.f);
            switch (tileId)
            {
                case 0: 
                    break;
                case 1: 
                    tiles.push_back(std::make_unique<Block>(levelId, position, 32.f));
                    break;
                case 2: 
                    tiles.push_back(std::make_unique<Coin>(position, 32.f));
                    break;
                case 3: 
                    tiles.push_back(std::make_unique<Spike>(position, 32.f));
                    break;
                case 4: 
                    tiles.push_back(std::make_unique<Enemy>(this, position, 32.f));
                    break;
                case 5: 
                    tiles.push_back(std::make_unique<Finish>(position, 32.f));
                    break;
                case 6: 
                    tiles.push_back(std::make_unique<Heart>(position, 32.f));
                    break;
                default:
                    break;
            }
        }
    }
    
    //tile = new Tile();
    //std::cout << currentWindow->getSize().y << std::endl;
    //tile->setPosition(0.3f,currentWindow->getSize().y - 256.f * 0.3f);
}

void LevelScene::render(sf::RenderTarget& target)
{
    Scene::render(target);
    
    
    target.setView(target.getDefaultView());
    target.draw(backgroundSprite);
    
    
    target.setView(camera);
    player->render(target);

    for (const auto& tile : tiles)
    {
        if (tile)
        {
            tile->render(target);
        }
    }
    
    target.setView(target.getDefaultView());
    target.draw(healthText);
    
    healthText.setString("Health " + std::to_string(player->getHealth()) + "/" + std::to_string(player->getMaxHealth()));
    if (isDied == true)
    {
        
        target.setView(target.getDefaultView());
        target.draw(endGameText);
        returnToMenuButton->render(target);
    }
    else if (isWon == true)
    {
        target.setView(target.getDefaultView());
        endGameText = sf::Text(mainFont, "You Won!", 64);
        endGameText.setPosition({currentWindow->getSize().x / 2.f - endGameText.getGlobalBounds().size.x /2.f, 
            currentWindow->getSize().y / 2.f - endGameText.getGlobalBounds().size.y /2.f});
        endGameText.setFillColor(sf::Color::Green);
        endGameText.setOutlineColor(sf::Color::Black);
        endGameText.setOutlineThickness(4.f);
        target.draw(endGameText);
        returnToMenuButton->render(target);
    }
    
}
void LevelScene::handleEvents(const sf::Event& event)
{
    Scene::handleEvents(event);
    if (isDied == true || isWon == true)
    {
        returnToMenuButton->handleEvents(event);
        return;
    }
    player->handleEvents(event);
}
void LevelScene::update(sf::Time deltaTime)
{
    
    if (isDied == true|| isWon == true)
    {
        return;
    }
    for (const auto& tile : tiles)
    {
        if (tile)
        {
            tile->update(deltaTime);
        }
    }
    
    player->update(deltaTime);
    camera.setCenter(player->getPosition());
    updateMap();
}

void LevelScene::updateMap()
{
    for (auto& tile : tiles)
    {
        if (tile && tile->destroyed == true)
        {
            // std::cout<< "Destroyed" << std::endl;
            tile.reset();
        }
    }
}

void LevelScene::loseScreen()
{
    
    isDied = true;
}

void LevelScene::winScreen()
{
    
    playerData->unlockedLevel++;
    isWon = true;
}

PlayerData* LevelScene::getPlayerData()
{
    return this->playerData;
}

bool LevelScene::isPointUnderMap(sf::Vector2f point)
{
    if (point.y > mapHeight * 32.f + 512.f)
    {
        return true;
    }
    return false;
}

