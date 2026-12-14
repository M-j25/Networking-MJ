
#include "Game.h"
#include "Tile.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window) : window(game_window)
{
  
}

Game::~Game()
{
    
}

bool Game::init()
{
    board = std::make_shared<Board>(window);
    board->init(); 


    if (!font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf"))
    {
        std::cout << "Font failed to load \n";
    }

    host_button = std::make_shared<sf::Text>(font);

    host_button->setString("Host");
    host_button->setCharacterSize(50);
    host_button->setFillColor(sf::Color::White);
    host_button->setPosition(sf::Vector2f(window.getSize().x * 4/5, window.getSize().y /5));

    
    join_button = std::make_shared<sf::Text>(font);

    join_button->setString("Join");
    join_button->setCharacterSize(50);
    join_button->setFillColor(sf::Color::White);
    join_button->setPosition(sf::Vector2f(window.getSize().x * 4 / 5, window.getSize().y * 7/ 10));
    


    return true;
}



void Game::update(float dt)
{
    if (server != nullptr)
    {
        server->CheckplayerCount();
    }
    std::vector<Move> moves = board->update();
    if (!moves.empty())
    {
        if(server != nullptr)
        {
            sf::Packet packet = server->packData("", moves.back().origin, moves.back().destination);
            server->send_move(packet);
           
        }
        if (client != nullptr)
        {
            sf::Packet packet = client->packData("", moves.back().origin, moves.back().destination);
            client->send_move(packet);
          
       
        }
    
    }
}

void Game::render()
{
    board->render();

    window.draw(*host_button);
    window.draw(*join_button);
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    board->mouseButtonPressed(event);

    if (game_state == MENU) 
    {
        if (host_button->getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            game_state = GAME;
            std::cout << "Creating server.\n";
            server = std::make_unique<Server>(board);
            server->init();
            server->run();
           
        }
        else if (join_button->getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            game_state = GAME;
            std::cout << "Attempting to connect to server.\n";
            client = std::make_unique<Client>(board);
            client->connect();
            client->run();
            
        }

    }


}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event);    
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{

}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}





