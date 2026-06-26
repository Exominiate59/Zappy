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
#include <poll.h>
#include "Server.hpp"
#include "Protocol.hpp"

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

}

void Server::_acceptClient()
{
    sockaddr_in clientAddr{};
    socklen_t   len = sizeof(clientAddr);

    int clientFd = accept(_serverFd, (sockaddr *)&clientAddr, &len);
    if (clientFd < 0)
        return;

    _clients.push_back({clientFd, ClientType::UNKNOWN, "", {}});
    sendWelcome(clientFd);
    std::cout << "  \033[32m\033[1m[+]\033[0m   " << inet_ntoa(clientAddr.sin_addr)
              << "   fd=" << clientFd << "\n";
}

void Server::_removeClient(int fd)
{
    for (auto &p : _players)
        if (p.fd == fd)
            broadcastPdi(p.id, _clients);
    close(fd);
    _players.erase(std::remove_if(_players.begin(), _players.end(),
        [fd](const Player &p) { return p.fd == fd; }), _players.end());
    _clients.erase(std::remove_if(_clients.begin(), _clients.end(),
        [fd](const Client &c) { return c.fd == fd; }), _clients.end());
    std::cout << "  \033[31m\033[1m[-]\033[0m   disconnected   fd=" << fd << "\n";
}

void Server::_spawnInitialEggs()
{
    for (const auto &team : _config.teamNames) {
        for (unsigned int i = 0; i < _config.clientsNb; i++) {
            Egg egg;
            egg.id = ++_nextEggId;
            egg.playerId = -1;
            egg.x = rand() % _config.width;
            egg.y = rand() % _config.height;
            egg.teamName = team;
            egg.ticksLeft = 0;
            egg.hatched = true;
            _eggs.push_back(egg);
        }
    }
}

void Server::_playerSpawn(Client &client, const std::string &line)
{
    Player p;
    p.id = ++_nextId;
    p.fd = client.fd;
    p.orientation = static_cast<Orientation>(rand() % 4 + 1);
    p.level = 1;
    p.teamName = line;

    auto it = std::find_if(_eggs.begin(), _eggs.end(),
        [&line](const Egg &e) { return e.hatched && e.teamName == line; });
    if (it != _eggs.end()) {
        p.x = it->x;
        p.y = it->y;
        int eggId = it->id;
        _eggs.erase(it);
        for (auto &c : _clients)
            if (c.type == ClientType::GUI)
                sendRaw(c.fd, "ebo #" + std::to_string(eggId) + "\n");
    } else {
        p.x = rand() % _config.width;
        p.y = rand() % _config.height;
    }

    _players.push_back(p);
    client.playerId = p.id;
    std::cout << "  \033[33m\033[1m[#" << p.id << "]\033[0m spawned"
              << "   team=" << p.teamName << "   pos=(" << p.x << "," << p.y << ")\n";
    sendPnw(p, _clients);
    for (auto &c : _clients)
        if (c.type == ClientType::GUI)
            sendPin(c.fd, p);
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

    if (client.buf.size() > 4096) {
        _removeClient(client.fd);
        return;
    }

    std::size_t pos;
    while ((pos = client.buf.find('\n')) != std::string::npos) {
        std::string line = client.buf.substr(0, pos);
        client.buf.erase(0, pos + 1);
        if (line.empty())
            continue;
        if (client.type == ClientType::UNKNOWN) {
            if (!handleHandshake(client, line, _config, _map)) {
                _removeClient(client.fd);
                return;
            }
            if (client.type == ClientType::AI)
                _playerSpawn(client, line);
            else if (client.type == ClientType::GUI) {
                for (const auto &p : _players) {
                    sendPnw(p, _clients);
                    sendPin(client.fd, p);
                }
                for (const auto &e : _eggs) {
                    int pid = (e.playerId > 0) ? e.playerId : 0;
                    sendRaw(client.fd, "enw #" + std::to_string(e.id) + " #"
                        + std::to_string(pid) + " "
                        + std::to_string(e.x) + " " + std::to_string(e.y) + "\n");
                    if (e.hatched)
                        sendRaw(client.fd, "eht #" + std::to_string(e.id) + "\n");
                }
            }
        }
        else {
            if (line.size() > 1024) {
                _removeClient(client.fd);
                return;
            }
            if (client.type == ClientType::GUI)
                handleGuiCmd(client, line, _players, _config, _map);
            else if (client.cmdQueue.size() < 10) {
                int ticks = getCmdTicks(line);
                client.cmdQueue.push_back({line, ticks, {}});
            }
        }
    }
}

void Server::_tick()
{
    for (auto &c : _clients) {
        if (c.type != ClientType::AI || c.cmdQueue.empty())
            continue;
        Player *p = nullptr;
        for (auto &pl : _players)
            if (pl.id == c.playerId) { p = &pl; break; }
        if (p && p->frozen && c.cmdQueue[0].cmd != "Incantation")
            continue;
        if (c.cmdQueue[0].cmd == "Incantation" && c.cmdQueue[0].participants.empty() && p) {
            std::vector<int> participants = checkIncantation(*p, _players, _map);
            if (participants.empty()) {
                sendRaw(c.fd, "ko\n");
                c.cmdQueue.erase(c.cmdQueue.begin());
                continue;
            }
            c.cmdQueue[0].participants = participants;
            sendRaw(c.fd, "Elevation underway\n");
            for (auto &pl : _players)
                for (int id : participants)
                    if (pl.id == id)
                        pl.frozen = true;
            std::string pic = "pic " + std::to_string(p->x) + " "
                + std::to_string(p->y) + " " + std::to_string(p->level);
            for (int id : participants)
                pic += " #" + std::to_string(id);
            pic += "\n";
            for (auto &cl : _clients)
                if (cl.type == ClientType::GUI)
                    sendRaw(cl.fd, pic);
        }
        c.cmdQueue[0].ticksLeft--;
        if (c.cmdQueue[0].ticksLeft <= 0) {
            if (c.cmdQueue[0].cmd == "Incantation" && p) {
                endIncantation(*p, c.cmdQueue[0].participants,
                    _players, _map, _clients);
            } else {
                handleAiCmd(c, c.cmdQueue[0].cmd, _players, _config, _map,
                    _clients, _eggs, _nextEggId);
            }
            c.cmdQueue.erase(c.cmdQueue.begin());
        }
    }
    std::vector<int> deadFds;
    for (auto &p : _players) {
        p.foodTicks--;
        if (p.foodTicks <= 0) {
            p.inventory.food--;
            p.foodTicks = 126;
            for (auto &c : _clients)
                if (c.type == ClientType::GUI)
                    sendPin(c.fd, p);
            if (p.inventory.food <= 0) {
                sendRaw(p.fd, "dead\n");
                for (auto &c : _clients)
                    if (c.type == ClientType::GUI)
                        sendRaw(c.fd, "pdi #" + std::to_string(p.id) + "\n");
                deadFds.push_back(p.fd);
            }
        }
    }
    for (auto &e : _eggs) {
        if (e.hatched)
            continue;
        e.ticksLeft--;
        if (e.ticksLeft <= 0) {
            e.hatched = true;
            for (auto &c : _clients)
                if (c.type == ClientType::GUI)
                    sendRaw(c.fd, "eht #" + std::to_string(e.id) + "\n");
        }
    }
    for (int fd : deadFds)
        _removeClient(fd);
    _respawnCounter++;
    if (_respawnCounter >= 20) {
        _map.respawnResources();
        _respawnCounter = 0;
        for (int y = 0; y < (int)_config.height; y++)
            for (int x = 0; x < (int)_config.width; x++)
                broadcastBct(x, y, _map.getTile(x, y), _clients);
    }
    _checkVictory();
}

void Server::_checkVictory()
{
    for (auto &teamName : _config.teamNames) {
        int count = 0;
        for (auto &p : _players)
            if (p.teamName == teamName && p.level >= 8)
                count++;
        if (count >= 6) {
            for (auto &c : _clients)
                if (c.type == ClientType::GUI)
                    sendRaw(c.fd, "seg " + teamName + "\n");
            std::cout << "  \033[32m\033[1m[WIN]\033[0m  " << teamName << " wins!\n";
            _running = false;
            return;
        }
    }
}

void Server::run()
{
    _initSocket();
    _spawnInitialEggs();

    while (_running) {
        std::vector<struct pollfd> fds;
        fds.push_back({_serverFd, POLLIN, 0});
        for (auto &client : _clients)
            fds.push_back({client.fd, POLLIN, 0});
        int timeout_ms = (_config.freq > 0) ? (1000 / _config.freq) : 100;
        int ready = poll(fds.data(), fds.size(), timeout_ms);
        if (ready < 0)
            break;

        if (fds[0].revents & POLLIN)
            _acceptClient();

        for (int i = (int)_clients.size() - 1; i >= 0; i--) {
            if (fds[i + 1].revents & POLLIN)
                _handleData(_clients[i]);
        }
        _tick();
    }
}
