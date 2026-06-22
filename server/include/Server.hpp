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
        
        void sendToGraphics(const std::string &msg);
        void notifyPlayerBroadcast(int playerNum, const std::string &msg);
        void notifyPlayerExpelled(int playerNum);
        void notifyPlayerFork(int playerNum);
        void notifyPlayerDrop(int playerNum, int resourceId);
        void notifyPlayerPick(int playerNum, int resourceId);
        void notifyPlayerDeath(int playerNum);
        void notifyIncantationStart(int x, int y, int level, const std::vector<int>& players);
        void notifyIncantationEnd(int x, int y, int result);
        void notifyEggLaid(int eggId, int playerNum, int x, int y);
        void notifyEggConnection(int eggId);
        void notifyEggDeath(int eggId);
        void notifyGameOver(const std::string &teamName);
        void notifyServerMessage(const std::string &msg);

        Config _config;
        int _serverFd;
        std::vector<struct pollfd> _fds;
        std::vector<ClientInfo> _clients;
};
