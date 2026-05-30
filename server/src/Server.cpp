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

Server::Server(const Config &config) : _config(config), _serverFd(-1)
{
}

Server::~Server()
{
    for (int fd : _clients)
        close(fd);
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

    _clients.push_back(clientFd);
    std::cout << "New client connected: fd=" << clientFd
              << " ip=" << inet_ntoa(clientAddr.sin_addr) << "\n";
}

void Server::_removeClient(int fd)
{
    close(fd);
    _clients.erase(std::remove(_clients.begin(), _clients.end(), fd), _clients.end());
    std::cout << "Client disconnected: fd=" << fd << "\n";
}

void Server::run()
{
    _initSocket();

    while (true) {
        fd_set readFds;
        FD_ZERO(&readFds);
        FD_SET(_serverFd, &readFds);

        int maxFd = _serverFd;
        for (int fd : _clients) {
            FD_SET(fd, &readFds);
            if (fd > maxFd)
                maxFd = fd;
        }

        int ready = select(maxFd + 1, &readFds, nullptr, nullptr, nullptr);
        if (ready < 0)
            break;

        if (FD_ISSET(_serverFd, &readFds))
            _acceptClient();

        for (int i = (int)_clients.size() - 1; i >= 0; i--) {
            int fd = _clients[i];
            if (!FD_ISSET(fd, &readFds))
                continue;
            char buf[4096];
            int n = recv(fd, buf, sizeof(buf) - 1, 0);
            if (n <= 0) {
                _removeClient(fd);
            } else {
                buf[n] = '\0';
                std::cout << "fd=" << fd << " received: " << buf;
            }
        }
    }
}
