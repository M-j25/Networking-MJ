#include "Server.h"


Server::Server(std::shared_ptr<Board> _board) : board(_board)
{

}

Server::~Server()
{


}
void Server::init() 
{
	if(listener == nullptr)
	{
		listener = std::make_unique<sf::TcpListener>();
	}

	if (listener->listen(53000) != sf::Socket::Status::Done)
	{
		std::cout << "Couldn't bind listener to port 53000\n";
	}
}

void Server::run()
{
	std::thread run_thread([&]{

		std::thread input_thread([&] {input(); });
		running = true;
		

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


			// Create a thread that listens to the connected socket, contructed inside the workders vector 
			workers.emplace_back([&] {
				listen(c_sock);
				std::cout << "Disconnect detected\n";
				std::lock_guard<std::mutex> lck(mutex); // guard access to connection vector

				for (int i = 0; i < connections.size(); i++)
				{
					if (connections[i]->getRemotePort() == c_sock.getRemotePort())
					{
						connections.erase(std::next(connections.begin(), i));
						break;
					}
				}
				});
			//input_thread.detach();
		}
		});
	run_thread.detach();
	
}


void Server::CheckplayerCount()
{
	int player = 0;
	board->setPlayerNum(0);

	for (std::unique_ptr<sf::TcpSocket>& connection : connections)
	{
		player++;
		sf::Packet temp = packData("", {-1,-1}, {-1,-1}, player);
		connection->send(temp);
	}
}



void Server::input()
{
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();


		std::lock_guard<std::mutex> lck(mutex);

		sf::Packet packet = packData(str.data());

		for (std::unique_ptr<sf::TcpSocket>& connection : connections)
		{
			connection->send(packet);
			
				//reinterpret_cast<char*>(str.data()), str.length());
		}
	}
}

void Server::listen(sf::TcpSocket& c_socket)
{
	// keep socket active until connection is no longer valid
	bool continue_receiving = true;

	sf::Packet packet;
	std::size_t recieved;

	char data[1028];
	std::size_t received;

	while (continue_receiving)
	{
		sf::Socket::Status status = c_socket.receive(packet);

		if(status == sf::Socket::Status::Disconnected)
		{
			continue_receiving = false;
			std::cout << "Disconnected\n";
		}

		relay(packet,c_socket);
		//relay(data, c_socket);
		std::lock_guard<std::mutex> lck(mutex);
		std::string string;
		sf::Vector2f origin;
		sf::Vector2f destination;
		int player_numC;
		unpackData(packet, string, origin, destination, player_numC);

		if(string.length() > 0)
		{
			std::cout << string << std::endl;
		
		}
		if (origin.x >= 0 && destination.x >= 0)
		{
			std::lock_guard<std::mutex> lck(board_mutex);
			board->moveByCoords(origin, destination);

		}
	}

	c_socket.disconnect();
}

void Server::relay(std::string buffer, sf::TcpSocket& c_socket)
{
	char* message = reinterpret_cast<char*>(buffer.data());

	std::lock_guard<std::mutex> lck(mutex);

	for (std::unique_ptr<sf::TcpSocket>& connection : connections)
	{
		if(connection->getRemotePort() != c_socket.getRemotePort())
		{
			connection->send(message, buffer.size());
		}
	
	}

}

void Server::relay(sf::Packet _packet, sf::TcpSocket& c_socket)
{
	std::string string;
	sf::Vector2f origin;
	sf::Vector2f destination;
	int player_numC;
	unpackData(_packet, string, origin, destination, player_numC);


	std::lock_guard<std::mutex> lck(mutex);
	int player_turn = 0;

	for (std::unique_ptr<sf::TcpSocket>& connection : connections)
	{
		if (connection->getRemotePort() != c_socket.getRemotePort())
		{
			player_turn++;
			sf::Packet temp = packData(string, origin, destination, player_turn);
			connection->send(temp);
		}

	}

}

sf::Packet Server::packData(std::string _string, sf::Vector2f _origin, sf::Vector2f _destination, int player_turn) const
{
	sf::Packet packet;
	packet << _string << _origin.x << _origin.y << _destination.x << _destination.y << player_turn;
	return packet;



}

void Server::unpackData(sf::Packet _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination, int &player_turn)
{
	_packet >> _string >> _origin.x >> _origin.y >> _destination.x >> _destination.y >> player_turn;

}

void Server::send_move(sf::Packet _packet)
{
	sf::Packet packet;
	packet = _packet;

	std::lock_guard<std::mutex> lck(mutex);

	 
	for (std::unique_ptr<sf::TcpSocket>& connection : connections)
	{
		connection->send(packet);
	
	}

}

