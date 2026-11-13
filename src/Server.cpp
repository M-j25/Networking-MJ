#include "Server.h"

void Server::init() 
{
	if(listener == nullptr)
	{
		listener = std::make_unique<sf::TcpListener>();
	}

	if (listener->listen(54000) != sf::Socket::Status::Done)
	{
		std::cout << "Couldn't bind listener to port 53000\n";
	}
}

void Server::run()
{
	while (running)
	{
		sf::TcpSocket& c_sock = *connections.emplace_back(std::make_unique<sf::TcpSocket>());

		if (listener->accept(c_sock) != sf::Socket::Status::Done)
		{
			connections.pop_back();
			std::cout << "connection failed to server side\n";
			continue;
		}

		std::cout << "Client connected @ " << c_sock.getRemotePort() << std::endl;
	}
}