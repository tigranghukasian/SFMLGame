#pragma once
#include "Game.h"
#include "LevelSelect.h"
#include "Scene.h"
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Texture.hpp"

class SelectorScene : public Scene
{
    
    //variables
private:
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite = sf::Sprite(backgroundTexture);
    std::vector<std::unique_ptr<LevelSelect>> levelSelects;
    //constdest
public:
    SelectorScene(Game* game, PlayerData& playerData,sf::Window* window);
    void render(sf::RenderTarget& target) override;
    void handleEvents(const sf::Event& event);
};
