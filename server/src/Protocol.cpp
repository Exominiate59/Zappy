/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Protocol.cpp
*/

#include <sstream>
#include <iostream>
#include <sys/socket.h>
#include "../include/Protocol.hpp"
#include "../include/Server.hpp"

void sendRaw(int fd, const std::string &msg)
{
    send(fd, msg.c_str(), msg.size(), 0);
}

void sendWelcome(int fd)
{
    sendRaw(fd, "WELCOME\n");
}

void sendGui(Client &client, const Config &config, Map &map)
{
    sendRaw(client.fd, "msz " + std::to_string(config.width)
        + " " + std::to_string(config.height) + "\n");

    for (const auto &team : config.teamNames)
        sendRaw(client.fd, "tna " + team + "\n");

    for (int y = 0; y < (int)config.height; y++) {
        for (int x = 0; x < (int)config.width; x++) {
            const Tile &t = map.getTile(x, y);
            std::ostringstream ss;
            ss << "bct " << x << " " << y
               << " " << t.food
               << " " << t.linemate
               << " " << t.deraumere
               << " " << t.sibur
               << " " << t.mendiane
               << " " << t.phiras
               << " " << t.thystame
               << "\n";
            sendRaw(client.fd, ss.str());
        }
    }
}

void sendAiHandshake(int fd, const Config &config)
{
    sendRaw(fd, std::to_string(config.clientsNb) + "\n");
    sendRaw(fd, std::to_string(config.width) + " "
        + std::to_string(config.height) + "\n");
}

bool handleHandshake(Client &client, const std::string &line,
    const Config &config, Map &map)
{
    if (line == "GRAPHIC") {
        client.type = ClientType::GUI;
        std::cout << "fd=" << client.fd << " identified as GUI\n";
        sendGui(client, config, map);
        return true;
    }
    for (const auto &team : config.teamNames) {
        if (line == team) {
            client.type = ClientType::AI;
            std::cout << "fd=" << client.fd << " identified as AI (team=" << team << ")\n";
            sendAiHandshake(client.fd, config);
            return true;
        }
    }
    std::cout << "fd=" << client.fd << " unknown handshake: " << line << "\n";
    sendRaw(client.fd, "ko\n");
    return false;
}
