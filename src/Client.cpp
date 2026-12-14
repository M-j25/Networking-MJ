#include "Client.h"
#include "Board.h";

Client::Client()
{

}
Client::Client(std::shared_ptr<Board> _board) : board(_board)
{

}

Client::~Client()
{

}

sf::Packet Client::packData(std::string _string, sf::Vector2f _origin, sf::Vector2f _destination) const
{
	sf::Packet packet;
	packet << _string << _origin.x << _origin.y << _destination.x << _destination.y;
	return packet;
}

void Client::unpackData(sf::Packet _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination)
{
	_packet >> _string >> _origin.x >> _origin.y >> _destination.x >> _destination.y;

	

}
void Client::send_move(sf::Packet _packet)
{
	sf::Packet packet;
	packet = _packet;


	if (connected)
	{
		socket->send(packet);

	}

}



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

void Client::input()
{

	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();

		if (connected)
		{
			socket->send(reinterpret_cast<char*>(str.data()), str.length());
		}
	
	}

}

void Client::run()
{
	std::thread run_thread([&] {
		running = true;
		std::thread input_thread([&] {input(); });
		input_thread.detach();

		while (running)
		{
			char static_buffer[1028];
			sf::Packet packet;
			while (connected)
			{
				std::size_t received;
				sf::Socket::Status status = socket->receive(static_buffer, 1028, received);

				if (status == sf::Socket::Status::Disconnected)
				{
					connected = false;
					std::cout << "Clean disconnect\n";
					socket->disconnect();
					break;
				}
				else
				{

					std::string string;
					sf::Vector2f origin;
					sf::Vector2f destination;
					unpackData(packet, string, origin, destination);
					if(string.length() > 0)
					{
						std::cout << string << std::endl;
					}

					//treat all data as string and append null terminator
					if (received < 1028) static_buffer[received] = '\0';
					std::cout << static_buffer << std::endl;
				}

			}




		}
	});
	run_thread.detach();

}
