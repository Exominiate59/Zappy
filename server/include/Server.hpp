/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Server.hpp
*/

#pragma once

#include <vector>
#include <string>
#include "Config.hpp"
#include "Map.hpp"
#include "Player.hpp"

enum class ClientType {
    UNKNOWN,
    GUI,
    AI
};

struct PendingCmd {
    std::string cmd;
    int ticksLeft;
    std::vector<int> participants;
};

struct Client {
    int fd;
    ClientType type;
    std::string buf;
    std::vector<PendingCmd> cmdQueue;
    int playerId = -1;
};

struct Egg {
    int id;
    int playerId;
    int x;
    int y;
    std::string teamName;
    int ticksLeft;
    bool hatched;
};

class Server {
    public:
        explicit Server(const Config &config);
        ~Server();

        void run();

    private:
        void _initSocket();
        void _acceptClient();
        void _removeClient(int fd);
        void _handleData(Client &client);
        void _playerSpawn(Client &client, const std::string &line);
        void _tick();
        void _checkVictory();
        void _spawnInitialEggs();

        Config _config;
        Map _map;
        int _serverFd;
        std::vector<Client> _clients;
        std::vector<Player> _players;
        std::vector<Egg> _eggs;
        int _nextEggId = 0;
        int _nextId = 0;
        int _respawnCounter = 0;
        bool _running = true;
};
