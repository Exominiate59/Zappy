/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Protocol.hpp
*/

#pragma once

#include <string>
#include <vector>
#include "Config.hpp"
#include "Map.hpp"
#include "Player.hpp"
#include "Commands.hpp"
#include "Tile.hpp"

struct Client;

void sendRaw(int fd, const std::string &msg);
void sendWelcome(int fd);
void sendGui(Client &client, const Config &config, Map &map);
void sendAiHandshake(int fd, const Config &config);
bool handleHandshake(Client &client, const std::string &line,
    const Config &config, Map &map);
void sendBct(int fd, int x, int y, const Tile &t);
void broadcastBct(int x, int y, const Tile &t, std::vector<Client> &clients);
void broadcastPdi(int playerId, std::vector<Client> &clients);
void sendPnw(const Player &p, std::vector<Client> &clients);
void sendPpo(int fd, const Player &p);
void sendPlv(int fd, const Player &p);
void sendPin(int fd, const Player &p);
void handleGuiCmd(Client &client, const std::string &line,
    std::vector<Player> &players, Config &config, Map &map);
void SendInventory(int fd, const Player &p);
void SendConnect_nbr(int fd, const Player &p,
    std::vector<Player> &players, const Config &config);
struct Egg;
void handleAiCmd(Client &client, const std::string &line,
    std::vector<Player> &players, const Config &config, Map &map,
    std::vector<Client> &clients, std::vector<Egg> &eggs, int &nextEggId);

