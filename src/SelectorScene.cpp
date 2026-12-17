#include "SelectorScene.h"

#include "LevelSelect.h"


SelectorScene::SelectorScene(Game* game, PlayerData& playerData, sf::Window* window)
{
    backgroundTexture = sf::Texture("Assets/SelectorBackground.png");
    backgroundSprite = sf::Sprite(backgroundTexture);
    auto mountains = std::make_unique<LevelSelect>(0,playerData.unlockedLevel, [game]() { game->goToLevelScene(0); });
    mountains->setPosition({60.f, 360.f});
    levelSelects.push_back(std::move(mountains));
    auto jungle = std::make_unique<LevelSelect>(1,playerData.unlockedLevel, [game]() { game->goToLevelScene(1); });
    jungle->setPosition({400.f, 60.f});
    levelSelects.push_back(std::move(jungle));
    auto desert = std::make_unique<LevelSelect>(2,playerData.unlockedLevel, [game]() { game->goToLevelScene(2); });
    desert->setPosition({780.f, 450.f});
    levelSelects.push_back(std::move(desert));
}

void SelectorScene::render(sf::RenderTarget& target)
{
    Scene::render(target);
    target.draw(backgroundSprite);
    for (auto& levelSelect: levelSelects)
    {
        levelSelect->render(target);
    }

}

void SelectorScene::handleEvents(const sf::Event& event)
{
    Scene::handleEvents(event);
    for (auto& levelSelect: levelSelects)
    {
        levelSelect->handleEvents(event);
    }
}
