/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Server.cpp
*/

#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "../include/Server.hpp"
#include "../include/Protocol.hpp"

Server::Server(const Config &config)
    : _config(config), _map(config.width, config.height), _serverFd(-1)
{
}

Server::~Server()
{
    for (auto &c : _clients)
        close(c.fd);
    if (_serverFd != -1)
        close(_serverFd);
}

void Server::_initSocket()
{
    _serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (_serverFd < 0)
        throw std::runtime_error("socket() failed");

    int opt = 1;
    setsockopt(_serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port        = htons(_config.port);

    if (bind(_serverFd, (sockaddr *)&addr, sizeof(addr)) < 0)
        throw std::runtime_error("bind() failed");
    if (listen(_serverFd, 10) < 0)
        throw std::runtime_error("listen() failed");

    std::cout << "Server listening on port " << _config.port << "\n";
}

void Server::_acceptClient()
{
    sockaddr_in clientAddr{};
    socklen_t   len = sizeof(clientAddr);

    int clientFd = accept(_serverFd, (sockaddr *)&clientAddr, &len);
    if (clientFd < 0)
        return;

    _clients.push_back({clientFd, ClientType::UNKNOWN, ""});
    sendWelcome(clientFd);
    std::cout << "New client: fd=" << clientFd
              << " ip=" << inet_ntoa(clientAddr.sin_addr) << "\n";
}

void Server::_removeClient(int fd)
{
    close(fd);
    _clients.erase(std::remove_if(_clients.begin(), _clients.end(),
        [fd](const Client &c) { return c.fd == fd; }), _clients.end());
    std::cout << "Client disconnected: fd=" << fd << "\n";
}

void Server::_handleData(Client &client)
{
    char buf[4096];
    int  n = recv(client.fd, buf, sizeof(buf) - 1, 0);
    if (n <= 0) {
        _removeClient(client.fd);
        return;
    }
    buf[n] = '\0';
    client.buf += buf;

    std::size_t pos;
    while ((pos = client.buf.find('\n')) != std::string::npos) {
        std::string line = client.buf.substr(0, pos);
        client.buf.erase(0, pos + 1);
        if (line.empty())
            continue;
        if (client.type == ClientType::UNKNOWN)
            handleHandshake(client, line, _config, _map);
        else
            std::cout << "fd=" << client.fd << " cmd: " << line << "\n";
    }
}

void Server::run()
{
    _initSocket();

    while (true) {
        fd_set readFds;
        FD_ZERO(&readFds);
        FD_SET(_serverFd, &readFds);

        int maxFd = _serverFd;
        for (auto &c : _clients) {
            FD_SET(c.fd, &readFds);
            if (c.fd > maxFd)
                maxFd = c.fd;
        }

        int ready = select(maxFd + 1, &readFds, nullptr, nullptr, nullptr);
        if (ready < 0)
            break;

        if (FD_ISSET(_serverFd, &readFds))
            _acceptClient();

        for (int i = (int)_clients.size() - 1; i >= 0; i--) {
            if (FD_ISSET(_clients[i].fd, &readFds))
                _handleData(_clients[i]);
        }
    }
}
