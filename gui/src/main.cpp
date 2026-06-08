/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** main.cpp
*/

#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <iostream>
#include <string>
#include "Args.hpp"
#include "GameState.hpp"
#include "Parser.hpp"
#include "Map.hpp"
#include "Eggs.hpp"
#include "Player.hpp"
#include "Team.hpp"

static void usage(const char *bin)
{
    std::cout << "USAGE: " << bin << " -p port -h machine\n"
              << "\tport\t\tport number of the server\n"
              << "\tmachine\t\thostname of the server\n";
}

std::optional<Args> parseArgs(int argc, char **argv)
{
    Args args;

    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "-p" && i + 1 < argc)
            args.port = static_cast<unsigned short>(std::stoi(argv[++i]));
        else if (std::string(argv[i]) == "-h" && i + 1 < argc)
            args.host = argv[++i];
    }
    if (args.port == 0) {
        usage(argv[0]);
        return std::nullopt;
    }
    return args;
}

static sf::TcpSocket *connectToServer(const Args &args)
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

static void handshake(sf::TcpSocket &socket)
{
    char buf[4096];
    std::size_t received = 0;

    (void)socket.receive(buf, sizeof(buf) - 1, received);
    buf[received] = '\0';
    std::cout << "Serveur: " << buf;

    std::string msg = "GRAPHIC\n";
    (void)socket.send(msg.c_str(), msg.size());
}

static void readServer(sf::TcpSocket &socket, Parser &parser, GameState &state)
{
    char data[4096];
    std::size_t recv = 0;

    if (socket.receive(data, sizeof(data) - 1, recv) == sf::Socket::Status::Done)
        parser.feed(std::string(data, recv), state);
}



static void gameLoop(sf::RenderWindow &window, sf::TcpSocket &socket)
{
    socket.setBlocking(false);

    GameState state;
    Parser parser;

    sf::Font font;
    if (!font.openFromFile("/System/Library/Fonts/Helvetica.ttc"))
        (void)font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        readServer(socket, parser, state);
        window.clear(sf::Color(20, 20, 20));
        drawMap(window, state);
        drawEggs(window, state);
        drawPlayers(window, state);
        drawLevelPlayers(window, state, font);
        drawTeams(window, state, font);
        window.display();
    }
}

int main(int argc, char **argv)
{
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "-help") {
            usage(argv[0]);
            return 0;
        }
    }

    auto args = parseArgs(argc, argv);
    if (!args)
        return 84;

    auto *socket = connectToServer(*args);
    if (!socket)
        return 84;

    handshake(*socket);

    sf::RenderWindow window(sf::VideoMode({1280, 720}), "Zappy GUI");
    window.setFramerateLimit(60);
    gameLoop(window, *socket);

    delete socket;
    return 0;
}
