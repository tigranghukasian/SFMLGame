#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include "Game.h"

int main()
{
	// Create the main window
	Game game;
	game.initializeWindow();
	game.initializeFirstScene();
 
	sf::Clock clock;
	// Start the game loop
	while (game.isRunning())
	{
		sf::Time deltaTime = clock.restart();
		// Process events
		game.pollEvents();
 
		game.update(deltaTime);
		game.render();
		
	}
	return 0;
}
