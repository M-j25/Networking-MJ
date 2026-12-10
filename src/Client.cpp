#include "Client.h"
#include "Board.h"

Client::Client(std::shared_ptr<Board> _board) : board(_board)
{

}

Client::~Client()
{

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

sf::Packet Client::packData(std::string _string = "", sf::Vector2f _origin = { -1,-1 }, sf::Vector2f _destination = { -1,-1 }) const
{
	sf::Packet packet;
	packet << _string << _origin.x << _origin.y << _destination.x << _destination.y;
	return packet;


	if (string.length() > 0)
	{
		std::cout << string << std::endl;

	}
}

void Client::unpackData(sf::Packet _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination)
{
	_packet >> _string >> _origin.x >> _origin.y >> _destination.x >> _destination.y;

	sf::Packet packet;
	sf::Socket::Status status = socket->receive(packet);

	

	unpackData(packet, string, origin, destination);


	std::string str;
	std::getline(std::cin, str);
	std::cin.clear();

	//sf::Packet packet = packData(str);


	if(connected)
	{
		i_socket.send(packet);
	
	}

	//unpackData(packet, string, origin, destination);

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
					//treat all data as string and append null terminator
					if (received < 1028) static_buffer[received] = '\0';
					std::cout << static_buffer << std::endl;
				}

			}




		}

	});

	run_thread.detach();


}
