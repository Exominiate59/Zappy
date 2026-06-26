/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** GameState.hpp
*/

#pragma once

#include <string>
#include <vector>
#include <map>
#include <set>
#include <array>
#include <optional>
#include <utility>

struct Tile {
    int food = 0;
    int linemate  = 0;
    int deraumere = 0;
    int sibur = 0;
    int mendiane = 0;
    int phiras = 0;
    int thystame = 0;
};

struct Player {
    int id = 0;
    int x = 0;
    int y = 0;
    int orientation = 1;
    int level = 1;
    std::string team = "";
    std::array<int, 7> inventory = {};
};

struct Broadcast {
    int         playerId = 0;
    std::string text     = "";
};

struct Incantation {
    int x = 0;
    int y = 0;
    int level = 0;
};

struct Egg {
    int  id = 0;
    int  playerId = 0;
    int  x = 0;
    int  y = 0;
    bool ready = false;
};

struct DyingPlayer {
    Player player;
    float timeLeft = 1.0f;
};

struct Hatching {
    int   x = 0;
    int   y = 0;
    float timeLeft = 1.0f;
};

struct Expulsion {
    int   x = 0;
    int   y = 0;
    float timeLeft = 0.6f;
};

struct GameState {
    int width = 0;
    int height = 0;
    int timeUnit = 0;

    std::vector<std::string> teams;
    std::vector<std::vector<Tile>> map;
    std::map<int, Player> players;
    std::map<int, Egg> eggs;
    std::map<int, DyingPlayer> dyingPlayers;
    std::optional<std::pair<int,int>> selectedTile;

    std::vector<Broadcast> broadcasts;
    std::vector<Incantation> incantations;
    std::vector<std::string> serverMessages;
    std::vector<Hatching> hatchings;
    std::vector<Expulsion> expulsions;
    std::set<std::string> awaitingPrints;
    std::string winner = "";
};