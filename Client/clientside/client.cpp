#include <boost/asio.hpp>
#include <iostream>
#include <fstream>

using boost::asio::ip::tcp;

void Reading(boost::asio::io_context* io, tcp::socket* socket)
{
	boost::asio::streambuf buffer;
	boost::asio::read_until(*socket, buffer, "\n");

	std::string msg((std::istreambuf_iterator<char>(&buffer)), {});

	std::cout << "Server: " << msg << std::endl;
}

void Messaging(boost::asio::io_context* io, tcp::socket* socket)
{
	std::string fileName;
	std::getline(std::cin, fileName);
	fileName += "\n";
	boost::asio::write(*socket, boost::asio::buffer(fileName));

	std::string filePath = "";
	std::getline(std::cin, filePath);
	std::ifstream file(filePath, std::ios::binary);
	file.seekg(0, std::ios::end);
	std::size_t fileSize = file.tellg();
	file.seekg(0, std::ios::beg);

	uint64_t fsize = fileSize;
	boost::asio::write(*socket, boost::asio::buffer(&fsize, sizeof(fsize)));

	char buffer[4096];
	while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
		boost::asio::write(*socket, boost::asio::buffer(buffer, file.gcount()));
		std::cout << "Arrived package" << std::endl;
	}
}

int main()
{
	std::string IP;
	std::string PORT;
	std::cout << "Please enter the IPV4 Number of receiver." << std::endl;
	std::getline(std::cin, IP);
	std::cout << "Please enter a not public port. You should write this port in the other device's program too." << std::endl;
	std::getline(std::cin, PORT);
	try {
		boost::asio::io_context io;

		tcp::resolver resolver(io);
		tcp::resolver::results_type endpoints = resolver.resolve(IP, PORT);

		tcp::socket socket(io);
		boost::asio::connect(socket, endpoints);

			Messaging(&io, &socket);
			std::cin.get();

	}
	catch (std::exception& e)
	{
		std::cerr << "err: " << e.what() << std::endl;
	}
}
