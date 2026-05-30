/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Server.hpp
*/

#pragma once

#include <vector>
#include <poll.h>
#include "Config.hpp"
#include "Client.hpp"

class Server {
    public:
        explicit Server(const Config &config);
        ~Server();
        void run();

    private:
        void _initSocket();
        void _acceptClient();
        void _removeClient(size_t index);
        void _handleClient(size_t index);

        Config _config;
        int _serverFd;
        std::vector<struct pollfd> _fds;
        std::vector<ClientInfo> _clients;
};
