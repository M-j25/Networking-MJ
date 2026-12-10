#pragma once
#include <SFML/Network.hpp>
#include <thread>
#include <vector>
#include <iostream>
#include <mutex>
#include <memory>
#include "board.h"


class Server
{

public:
	Server(std::shared_ptr<Board> _board);
	~Server();
	void init();
	void run();
	void listen(sf::TcpSocket& c_socket);
	void send(std::string buffer, sf::TcpSocket& c_socket, sf::Packet packet);
	void input();
	void relay(std::string buffer, sf::TcpSocket& c_socket);

	std::atomic<bool> running = false;
	std::atomic<bool> connected = false;


	sf::Packet packData(std::string _string, sf::Vector2f _origin, sf::Vector2f _destination) const;
	void unpackData(sf::Packet _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination);


	

private:
	std::vector<std::thread> workers;
	std::vector<std::unique_ptr<sf::TcpSocket>> connections;
	std::unique_ptr<sf::TcpListener> listener;

	std::shared_ptr<Board> board;
	std::unique_ptr<sf::TcpSocket> socket;

	//bool running = true;
	std::mutex mutex;

	sf::TcpSocket i_socket;

	std::string string;
	sf::Vector2f origin;
	sf::Vector2f destination;






	
	



	
	


	







};
