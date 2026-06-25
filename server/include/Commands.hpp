/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Commands.hpp
*/

#pragma once

#include "Player.hpp"
#include "Map.hpp"
#include <string>
#include <vector>
struct Client;
struct Egg;

std::string cmdForward(Player &player, Map &map);
std::string cmdRight(Player &player);
std::string cmdLeft(Player &player);
std::string cmdTake(Player &player, Map &map, const std::string &obj);
std::string cmdSet(Player &player, Map &map, const std::string &obj);
std::string cmdLook(Player &player, Map &map, std::vector<Player> &players);
int getCmdTicks(const std::string &cmd);
void cmdBroadcast(Player &sender, const std::string &msg,
    std::vector<Player> &players, Map &map, std::vector<Client> &clients);
std::string cmdEject(Player &player, std::vector<Player> &players, Map &map,
    std::vector<Client> &clients, std::vector<Egg> &eggs);
std::string cmdFork(Player &player, std::vector<Egg> &eggs, int &nextEggId,
    std::vector<Client> &clients);

struct IncantationReq {
    int nbPlayers;
    int linemate, deraumere, sibur, mendiane, phiras, thystame;
};

const IncantationReq &getIncantationReq(int level);
std::vector<int> checkIncantation(Player &player, std::vector<Player> &players, Map &map);
void endIncantation(Player &player, std::vector<int> &participants,
    std::vector<Player> &players, Map &map, std::vector<Client> &clients);
