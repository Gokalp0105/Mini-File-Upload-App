#include <boost/asio.hpp>
#include <iostream>
#include <fstream>

using boost::asio::ip::tcp;

std::string bTS(boost::asio::streambuf& buffer)
{
	std::istream is(&buffer);
	std::string msg;
	std::getline(is, msg);
	return msg;
}

void Reading(boost::asio::io_context* io, tcp::socket* socket, std::string filePath, tcp::endpoint& ep, tcp::acceptor& acc)
{
	std::string fileName;
	boost::asio::streambuf buff;
	boost::asio::read_until(*socket, buff, "\n");
	fileName = bTS(buff);

	uint64_t fsize = 0;

	boost::asio::read(*socket, boost::asio::buffer(&fsize, sizeof(fsize)));

	std::ofstream out(filePath + fileName, std::ios::binary);

	// 2) Parça parça oku
	std::size_t remaining = fsize;
	char buffer[4096];
	while (remaining > 0) {
		std::size_t to_read = std::min<std::size_t>(remaining, sizeof(buffer));
		std::size_t n = boost::asio::read(*socket, boost::asio::buffer(buffer, to_read));
		out.write(buffer, n);
		remaining -= n;
		std::cout << "Arrived package" << std::endl;
	}
	acc.accept(*io, ep);
	Reading(io, socket, filePath, ep, acc);
}

int main()
{
	std::string filePath;
	std::cout << "Please enter the filepath that you want to create." << std::endl;
	std::getline(std::cin, filePath);
	int port;
	std::cout << "Please enter a not public port. You should write this port in the other device's program too." << std::endl;
	std::cin >> port;
	try {
		boost::asio::io_context io;
		tcp::endpoint endpoint(tcp::v4(), port);
		
		tcp::acceptor accept(io, endpoint);

		tcp::socket socket(io);

		accept.accept(socket);
		Reading(&io, &socket, filePath, endpoint, accept);
		std::cin.get();

	}
	catch (std::exception& e)
	{
		std::cerr << "err: " << e.what() << std::endl;
	}
}

