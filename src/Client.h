#pragma once

#include <SFML/Network.hpp>
#include <iostream>
#include <atomic>
#include <thread>
#include "board.h"


class Client
{

public:

	Client(std::shared_ptr<Board> _board);
	~Client();

	sf::Packet packData(std::string _string = "", sf::Vector2f _origin = { -1,-1 }, sf::Vector2f _destination = { -1,-1 }, int player_turn = -1) const;
	void unpackData(sf::Packet _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination, int &player_turn);
	void connect();
	void input();
	void run();
	void send_move(sf::Packet _packet);
	std::atomic<bool> running = false;
	std::atomic<bool> connected = false;

private:
	std::unique_ptr<sf::TcpSocket> socket;
	std::shared_ptr<Board> board;
	










};
