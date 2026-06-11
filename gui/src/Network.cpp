/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Network.cpp
*/

#include <iostream>
#include "Network.hpp"

sf::TcpSocket *connectToServer(const Args &args)
{
    auto *socket = new sf::TcpSocket();
    auto ip = sf::IpAddress::resolve(args.host);

    if (!ip || socket->connect(*ip, args.port) != sf::Socket::Status::Done) {
        std::cerr << "Erreur: impossible de se connecter a "
                  << args.host << ":" << args.port << "\n";
        delete socket;
        return nullptr;
    }
    std::cout << "Connecte au serveur " << args.host << ":" << args.port << "\n";
    return socket;
}

void handshake(sf::TcpSocket &socket)
{
    char buf[4096];
    std::size_t received = 0;

    (void)socket.receive(buf, sizeof(buf) - 1, received);
    buf[received] = '\0';
    std::cout << "Serveur: " << buf;

    std::string msg = "GRAPHIC\n";
    (void)socket.send(msg.c_str(), msg.size());
}

void readServer(sf::TcpSocket &socket, Parser &parser, GameState &state)
{
    char data[4096];
    std::size_t recv = 0;
    sf::Socket::Status status;

    do {
        recv = 0;
        status = socket.receive(data, sizeof(data), recv);
        if (status == sf::Socket::Status::Done && recv > 0)
            parser.feed(std::string(data, recv), state);
    } while (status == sf::Socket::Status::Done);
}
