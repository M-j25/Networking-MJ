#pragma once

#include <SFML/Network.hpp>
#include <iostream>
#include <atomic>
#include <thread>
#include "Board.h"


class Client
{

public:
	Client(std::shared_ptr<Board> _board);
	~Client();

	void connect();
	void input();
	void run();
	std::atomic<bool> running = false;
	std::atomic<bool> connected = false;

	sf::Packet packData(std::string _string, sf::Vector2f _origin, sf::Vector2f _destination) const;
	void unpackData(sf::Packet _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination);

private:
	std::unique_ptr<sf::TcpSocket> socket;
	std::shared_ptr<Board> board;

	sf::TcpSocket i_socket;

	std::string string;
	sf::Vector2f origin;
	sf::Vector2f destination;

	
	








};
