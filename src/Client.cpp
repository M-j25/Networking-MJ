#include "Client.h"

void Client::connect()
{
	if(socket == nullptr)
	{
		socket = std::make_unique<sf::TcpSocket>();
	}

	if (socket->connect(*sf::IpAddress::fromString("127.0.0.1"), 53000) == sf::Socket::Status::Done) 
	{
		std::cout << "Your Connected\n";
		connected = true;
	}
	else 
	{
		std::cout << "failed to connect to 127.0.0.1::53000\n";
	}

}
