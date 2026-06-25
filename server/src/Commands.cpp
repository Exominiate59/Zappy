/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Commands.cpp
*/

#include "Commands.hpp"
#include "Tile.hpp"
#include <cmath>
#include "Protocol.hpp"
#include "Server.hpp"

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
    if (cmd == "Fork")
        return 42;
    if (cmd == "Inventory")
        return 1;
    if (cmd == "Connect_nbr")
        return 0;
    return 7;
}

void cmdBroadcast(Player &sender, const std::string &msg,
    std::vector<Player> &players, Map &map, std::vector<Client> &clients)
{
    for (auto &p : players) {
        if (p.fd == sender.fd)
            continue;
        if (p.x == sender.x && p.y == sender.y) {
            sendRaw(p.fd, "message 0, " + msg + "\n");
            continue;
        }
        double dx = p.x - sender.x;
        double dy = p.y - sender.y;
        if (dx > map.getWidth() / 2.0) dx -= map.getWidth();
        if (dx < -map.getWidth() / 2.0) dx += map.getWidth();
        if (dy > map.getHeight() / 2.0) dy -= map.getHeight();
        if (dy < -map.getHeight() / 2.0) dy += map.getHeight();
        double angle = atan2(-dy, dx);
        int shift = (p.orientation - 1) * 2;
        int dir = (int)round(angle / (M_PI / 4.0));
        dir = (dir - shift + 8) % 8;
        if (dir == 0) dir = 8;
        sendRaw(p.fd, "message " + std::to_string(dir) + ", " + msg + "\n");
    }
    for (auto &c : clients)
        if (c.type == ClientType::GUI)
            sendRaw(c.fd, "pbc #" + std::to_string(sender.id) + " " + msg + "\n");
}

std::string cmdEject(Player &player, std::vector<Player> &players, Map &map,
    std::vector<Client> &clients, std::vector<Egg> &eggs)
{
    bool ejected = false;
    int dx = 0, dy = 0, K = 0;

    switch (player.orientation) {
        case NORTH: dy = -1; K = 5; break;
        case SOUTH: dy =  1; K = 1; break;
        case EAST:  dx =  1; K = 7; break;
        case WEST:  dx = -1; K = 3; break;
    }
    for (auto &p : players) {
        if (p.fd == player.fd)
            continue;
        if (p.x == player.x && p.y == player.y) {
            p.x = map.wrap(p.x + dx, map.getWidth());
            p.y = map.wrap(p.y + dy, map.getHeight());
            sendRaw(p.fd, "eject: " + std::to_string(K) + "\n");
            for (auto &c : clients)
                if (c.type == ClientType::GUI)
                    sendPpo(c.fd, p);
            ejected = true;
        }
    }
    auto it = eggs.begin();
    while (it != eggs.end()) {
        if (it->x == player.x && it->y == player.y) {
            for (auto &c : clients)
                if (c.type == ClientType::GUI)
                    sendRaw(c.fd, "edi #" + std::to_string(it->id) + "\n");
            it = eggs.erase(it);
            ejected = true;
        } else {
            ++it;
        }
    }
    for (auto &c : clients)
        if (c.type == ClientType::GUI)
            sendRaw(c.fd, "pex #" + std::to_string(player.id) + "\n");
    return ejected ? "ok\n" : "ko\n";
}

std::string cmdFork(Player &player, std::vector<Egg> &eggs, int &nextEggId,
    std::vector<Client> &clients)
{
    Egg egg;
    egg.id = ++nextEggId;
    egg.playerId = player.id;
    egg.x = player.x;
    egg.y = player.y;
    egg.teamName = player.teamName;
    egg.ticksLeft = 600;
    egg.hatched = false;
    eggs.push_back(egg);

    for (auto &c : clients) {
        if (c.type == ClientType::GUI) {
            sendRaw(c.fd, "pfk #" + std::to_string(player.id) + "\n");
            sendRaw(c.fd, "enw #" + std::to_string(egg.id) + " #"
                + std::to_string(player.id) + " "
                + std::to_string(egg.x) + " " + std::to_string(egg.y) + "\n");
        }
    }

    return "ok\n";
}

static const IncantationReq INCANTATION_TABLE[7] = {
    {1, 1, 0, 0, 0, 0, 0},
    {2, 1, 1, 1, 0, 0, 0},
    {2, 2, 0, 1, 0, 2, 0},
    {4, 1, 1, 2, 0, 1, 0},
    {4, 1, 2, 1, 3, 0, 0},
    {6, 1, 2, 3, 0, 1, 0},
    {6, 2, 2, 2, 2, 2, 1},
};

const IncantationReq &getIncantationReq(int level)
{
    return INCANTATION_TABLE[level - 1];
}

std::vector<int> checkIncantation(Player &player, std::vector<Player> &players, Map &map)
{
    if (player.level < 1 || player.level > 7)
        return {};
    const IncantationReq &req = getIncantationReq(player.level);
    Tile &t = map.getTile(player.x, player.y);

    if (t.linemate < req.linemate || t.deraumere < req.deraumere
        || t.sibur < req.sibur || t.mendiane < req.mendiane
        || t.phiras < req.phiras || t.thystame < req.thystame)
        return {};

    std::vector<int> participants;
    for (auto &p : players) {
        if (p.x == player.x && p.y == player.y && p.level == player.level)
            participants.push_back(p.id);
    }
    if ((int)participants.size() < req.nbPlayers)
        return {};
    return participants;
}

void endIncantation(Player &player, std::vector<int> &participants,
    std::vector<Player> &players, Map &map, std::vector<Client> &clients)
{
    std::vector<int> check = checkIncantation(player, players, map);
    bool success = !check.empty();

    for (auto &c : clients)
        if (c.type == ClientType::GUI)
            sendRaw(c.fd, "pie " + std::to_string(player.x) + " "
                + std::to_string(player.y) + " "
                + (success ? "ok" : "ko") + "\n");

    for (auto &p : players) {
        for (int id : participants) {
            if (p.id == id) {
                p.frozen = false;
                if (success)
                    sendRaw(p.fd, "Current level: "
                        + std::to_string(player.level + 1) + "\n");
                break;
            }
        }
    }

    if (success) {
        const IncantationReq &req = getIncantationReq(player.level);
        Tile &t = map.getTile(player.x, player.y);
        t.linemate -= req.linemate;
        t.deraumere -= req.deraumere;
        t.sibur -= req.sibur;
        t.mendiane -= req.mendiane;
        t.phiras -= req.phiras;
        t.thystame -= req.thystame;

        broadcastBct(player.x, player.y, t, clients);

        for (auto &p : players)
            for (int id : participants)
                if (p.id == id) {
                    p.level++;
                    for (auto &c : clients)
                        if (c.type == ClientType::GUI)
                            sendPlv(c.fd, p);
                }
    } else {
        sendRaw(player.fd, "ko\n");
    }
}