#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include "Game.h"

int main()
{
	// Create the main window
	Game game;
	game.initializeWindow();
	game.initializeData();
	game.goToSelectorScreen();
 
	sf::Clock clock;
	// Start the game loop
	while (game.isRunning())
	{
		sf::Time deltaTime = clock.restart();
		if (deltaTime.asSeconds() > 0.1f)
		{
			deltaTime = clock.restart();
		}
		// Process events
		game.pollEvents();
 
		game.update(deltaTime);
		game.render();
		
	}
	return 0;
}
