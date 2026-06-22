/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Server.cpp
*/

#include <iostream>
#include <stdexcept>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "../include/Server.hpp"

Server::Server(const Config &config) : _config(config), _serverFd(-1)
{
}

Server::~Server()
{
    for (auto &pfd : _fds)
        close(pfd.fd);
}

void Server::_initSocket()
{
    _serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (_serverFd < 0)
        throw std::runtime_error("socket() failed");

    int opt = 1;
    setsockopt(_serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(_config.port);

    if (bind(_serverFd, (sockaddr *)&addr, sizeof(addr)) < 0)
        throw std::runtime_error("bind() failed");
    if (listen(_serverFd, 10) < 0)
        throw std::runtime_error("listen() failed");

    _fds.push_back({_serverFd, POLLIN, 0});
    std::cout << "Server listening on port " << _config.port << "\n";
}

void Server::_acceptClient()
{
    sockaddr_in clientAddr{};
    socklen_t len = sizeof(clientAddr);

    int clientFd = accept(_serverFd, (sockaddr *)&clientAddr, &len);
    if (clientFd < 0)
        return;
    send(clientFd, "WELCOME\n", 8, 0);
    _fds.push_back({clientFd, POLLIN, 0});
    _clients.push_back({clientFd, false, false, "", ""});
    std::cout << "New client connected: fd=" << clientFd
              << " ip=" << inet_ntoa(clientAddr.sin_addr) << "\n";
}

void Server::sendToGraphics(const std::string &msg)
{
    for (const auto &client : _clients) {
        if (client.authenticated && client.isGraphic) {
            send(client.fd, msg.c_str(), msg.size(), 0);
        }
    }
}

void Server::notifyPlayerBroadcast(int playerNum, const std::string &msg)
{
    std::string packet = "pbc " + std::to_string(playerNum) + " " + msg + "\n";
    sendToGraphics(packet);
}

void Server::notifyPlayerExpelled(int playerNum)
{
    std::string packet = "pex " + std::to_string(playerNum) + "\n";
    sendToGraphics(packet);
}

void Server::notifyPlayerFork(int playerNum)
{
    std::string packet = "pfk " + std::to_string(playerNum) + "\n";
    sendToGraphics(packet);
}

void Server::notifyPlayerDrop(int playerNum, int resourceId)
{
    std::string packet = "pdr " + std::to_string(playerNum) + " " + std::to_string(resourceId) + "\n";
    sendToGraphics(packet);
}

void Server::notifyPlayerPick(int playerNum, int resourceId)
{
    std::string packet = "pgt " + std::to_string(playerNum) + " " + std::to_string(resourceId) + "\n";
    sendToGraphics(packet);
}

void Server::notifyPlayerDeath(int playerNum)
{
    std::string packet = "pdi " + std::to_string(playerNum) + "\n";
    sendToGraphics(packet);
}

void Server::notifyIncantationStart(int x, int y, int level, const std::vector<int>& players)
{
    std::string packet = "pic " + std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(level);
    for (int p : players) {
        packet += " " + std::to_string(p);
    }
    packet += "\n";
    sendToGraphics(packet);
}

void Server::notifyIncantationEnd(int x, int y, int result)
{
    std::string packet = "pie " + std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(result) + "\n";
    sendToGraphics(packet);
}

void Server::notifyEggLaid(int eggId, int playerNum, int x, int y)
{
    std::string packet = "enw " + std::to_string(eggId) + " " + std::to_string(playerNum) + " " + std::to_string(x) + " " + std::to_string(y) + "\n";
    sendToGraphics(packet);
}

void Server::notifyEggConnection(int eggId)
{
    std::string packet = "ebo " + std::to_string(eggId) + "\n";
    sendToGraphics(packet);
}

void Server::notifyEggDeath(int eggId)
{
    std::string packet = "edi " + std::to_string(eggId) + "\n";
    sendToGraphics(packet);
}

void Server::notifyGameOver(const std::string &teamName)
{
    std::string packet = "seg " + teamName + "\n";
    sendToGraphics(packet);
}

void Server::notifyServerMessage(const std::string &msg)
{
    std::string packet = "smg " + msg + "\n";
    sendToGraphics(packet);
}

void Server::_removeClient(size_t index)
{
    std::cout << "Client disconnected: fd=" << _fds[index].fd << "\n";
    close(_fds[index].fd);
    _fds.erase(_fds.begin() + index);
    _clients.erase(_clients.begin() + index - 1);
}

void Server::_handleClient(size_t index)
{
    char buf[4096];
    int n = recv(_fds[index].fd, buf, sizeof(buf) - 1, 0);

    if (n <= 0) {
        _removeClient(index);
        return;
    }
    buf[n] = '\0';
    ClientInfo &client = _clients[index - 1];
    client.buffer += buf;

    size_t pos = client.buffer.find('\n');
    if (pos == std::string::npos)
        return;
    std::string cmd = client.buffer.substr(0, pos);
    client.buffer.erase(0, pos + 1);

    if (!client.authenticated) {
        if (cmd == "GRAPHIC") {
            client.authenticated = true;
            client.isGraphic = true;
            return;
        } else {
            bool found = false;
            for (const auto &team : _config.teamNames) {
                if (cmd == team) {
                    found = true;
                    break;
                }
            }
            if (found) {
                client.authenticated = true;
                client.teamName = cmd;
                std::string response = std::to_string(_config.clientsNb) + "\n"
                    + std::to_string(_config.width) + " "
                    + std::to_string(_config.height) + "\n";
                send(client.fd, response.c_str(), response.size(), 0); 
            } else {
                _removeClient(index);
                return;
            }
        }
    }
}

void Server::run()
{
    _initSocket();

    while (true) {
        int ready = poll(_fds.data(), _fds.size(), -1);
        if (ready < 0)
            break;

        if (_fds[0].revents & POLLIN)
            _acceptClient();

        for (size_t i = _fds.size() - 1; i >= 1; i--) {
            if (_fds[i].revents & POLLIN)
                _handleClient(i);
        }
    }
}
