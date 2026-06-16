/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Commands.cpp
*/

#include "../include/Commands.hpp"
#include "../include/Tile.hpp"

std::string cmdRight(Player &player)
{
    player.orientation = static_cast<Orientation>(player.orientation % 4 + 1);
    return "ok\n";
}

std::string cmdLeft(Player &player)
{
    player.orientation = static_cast<Orientation>((player.orientation + 2) % 4 + 1);
    return "ok\n";
}

std::string cmdForward(Player &player, Map &map)
{
    switch(player.orientation) {
        case NORTH:
            player.y -= 1;
            break;
        case SOUTH:
            player.y += 1;
            break;
        case EAST:
            player.x += 1;
            break;
        case WEST:
            player.x -= 1;
            break;
    }
    player.x = map.wrap(player.x, map.getWidth());
    player.y = map.wrap(player.y, map.getHeight());
    return "ok\n";
}

static bool getResource(const std::string &obj, int Tile::*&tileRes, int Inventory::*&invRes)
{
    if (obj == "food") {
        tileRes = &Tile::food;
        invRes = &Inventory::food;
    } else if (obj == "linemate") {
        tileRes = &Tile::linemate;
        invRes = &Inventory::linemate;
    } else if (obj == "deraumere") {
        tileRes = &Tile::deraumere;
        invRes = &Inventory::deraumere;
    } else if (obj == "sibur") {
        tileRes = &Tile::sibur;
        invRes = &Inventory::sibur;
    } else if (obj == "mendiane") {
        tileRes = &Tile::mendiane;
        invRes = &Inventory::mendiane;
    } else if (obj == "phiras") {
        tileRes = &Tile::phiras;
        invRes = &Inventory::phiras;
    } else if (obj == "thystame") {
        tileRes = &Tile::thystame;
        invRes = &Inventory::thystame; 
    } else
        return false;
    return true;
}

std::string cmdTake(Player &player, Map &map, const std::string &obj)
{
    int Tile::*tileRes;
    int Inventory::*invRes;

    if (!getResource(obj, tileRes, invRes))
        return "ko\n";
    Tile &t = map.getTile(player.x, player.y);
    if (t.*tileRes <= 0)
        return "ko\n";
    t.*tileRes -= 1;
    player.inventory.*invRes += 1;
    return "ok\n";
}

std::string cmdSet(Player &player, Map &map, const std::string &obj)
{
    int Tile::*tileRes;
    int Inventory::*invRes;

    if (!getResource(obj, tileRes, invRes))
        return "ko\n";
    if (player.inventory.*invRes <= 0)
        return "ko\n";
    Tile &t = map.getTile(player.x, player.y);
    player.inventory.*invRes -= 1;
    t.*tileRes += 1;
    return "ok\n";
}

static std::string tileContent(int tx, int ty, Map &map,
    std::vector<Player> &players)
{
    std::string res;
    for (auto &pl : players) {
        if (pl.x == tx && pl.y == ty)
            res += "player ";
    }
    Tile &t = map.getTile(tx, ty);
    for (int i = 0; i < t.food; i++) res += "food ";
    for (int i = 0; i < t.linemate; i++) res += "linemate ";
    for (int i = 0; i < t.deraumere; i++) res += "deraumere ";
    for (int i = 0; i < t.sibur; i++) res += "sibur ";
    for (int i = 0; i < t.mendiane; i++) res += "mendiane ";
    for (int i = 0; i < t.phiras; i++) res += "phiras ";
    for (int i = 0; i < t.thystame; i++) res += "thystame ";
    if (!res.empty() && res.back() == ' ')
        res.pop_back();
    return res;
}

std::string cmdLook(Player &player, Map &map, std::vector<Player> &players)
{
    int fx = 0, fy = 0, sx = 0, sy = 0;

    switch (player.orientation) {
        case NORTH:
            fy = -1;
            sx = 1;
            break;
        case SOUTH:
            fy = 1;
            sx = -1;
            break;
        case EAST:
            fx = 1;
            sy = 1;
            break;
        case WEST:
            fx = -1;
            sy = -1;
            break;
    }
    std::string res = "[";
    bool first = true;
    for (int i = 0; i <= player.level; i++) {
        for (int j = -i; j <= i; j++) {
            if (!first)
                res += ", ";
            first = false;
            int tx = player.x + i * fx + j * sx;
            int ty = player.y + i * fy + j * sy;
            tx = map.wrap(tx, map.getWidth());
            ty = map.wrap(ty, map.getHeight());
            res += tileContent(tx, ty, map, players);
        }
    }
    res += "]\n";
    return res;
}

int getCmdTicks(const std::string &cmd)
{
    if (cmd == "Incantation")
        return 300;
    return 7;
}