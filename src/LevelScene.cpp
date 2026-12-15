#include "LevelScene.h"

#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

#include "Tile.h"
#include "BlockTile.h"


LevelScene::LevelScene(sf::Window* window)
{
    currentWindow = window;
    camera.setSize({640, 480});
    initPlayer();
    initMap();
}

LevelScene::~LevelScene()
{
    delete player;
}

const std::vector<std::unique_ptr<Tile>>& LevelScene::getAllTiles() const
{
    return tiles;
}


void LevelScene::initPlayer()
{
    player = new Player(this);
    player->setPosition(sf::Vector2f(32,0));
}

void LevelScene::initMap()
{
    std::ifstream f("Assets/MapData/TestLevel.json");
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
                    tiles.push_back(std::make_unique<BlockTile>(x, y));
                    tiles.back()->setPosition(position);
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
    target.setView(camera);
    player->render(target);

    for (const auto& tile : tiles)
    {
        if (tile)
        {
            tile->render(target);
        }
    }
    //block->render(target);
}
void LevelScene::handleEvents(const sf::Event& event)
{
    Scene::handleEvents(event);
    player->handleEvents(event);
}
void LevelScene::update(sf::Time deltaTime)
{
    player->update(deltaTime);
    std::cout << deltaTime.asSeconds() << std::endl;
    camera.setCenter(player->getPosition());
}

