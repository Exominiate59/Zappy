/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Server.hpp
*/

#pragma once

#include <vector>
#include "Config.hpp"

class Server {
public:
    explicit Server(const Config &config);
    ~Server();

    void run();

private:
    void    _initSocket();
    void    _acceptClient();
    void    _removeClient(int fd);

    Config              _config;
    int                 _serverFd;
    std::vector<int>    _clients;
};
