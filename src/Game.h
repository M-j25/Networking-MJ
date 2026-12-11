
#pragma once

#include <SFML/Graphics.hpp>
#include "Board.h"
#include "Client.h"
#include "Server.h"

class Game
{
 public:
	Game(sf::RenderWindow& window);
	~Game();
	bool init();
	void update(float dt);
	void render();
	void mouseButtonPressed(const sf::Event::MouseButtonPressed* event);
	void mouseButtonReleased(const sf::Event::MouseButtonReleased* event);
	void keyPressed(const sf::Event::KeyPressed* event);
	void keyReleased(const sf::Event::KeyReleased* event);
	void mouseMoved(const sf::Event::MouseMoved* event);

 private:
	sf::RenderWindow& window;

	sf::Font font;
	std::shared_ptr<Board> board;
	std::shared_ptr<Server> server;
	std::shared_ptr<Client> client;

	std::shared_ptr<sf::Text> host_button;
	std::shared_ptr<sf::Text> join_button;


	int game_state = MENU;
	enum Screen 
	{
		MENU,
		GAME,
	}; 

struct Move
{
public:
	sf::Vector2f origin;
	sf::Vector2f destination;

};

};

