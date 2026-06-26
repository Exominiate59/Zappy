/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Protocol.cpp
*/

#include <sstream>
#include <iostream>
#include <sys/socket.h>
#include "Protocol.hpp"
#include "Server.hpp"

void sendRaw(int fd, const std::string &msg)
{
    if (fd < 0) return;
    send(fd, msg.c_str(), msg.size(), MSG_NOSIGNAL);
}

void sendWelcome(int fd)
{
    sendRaw(fd, "WELCOME\n");
}

static std::string formatBct(int x, int y, Map &map)
{
    const Tile &t = map.getTile(x, y);
    std::ostringstream ss;
    ss << "bct " << x << " " << y
       << " " << t.food
       << " " << t.linemate
       << " " << t.deraumere
       << " " << t.sibur
       << " " << t.mendiane
       << " " << t.phiras
       << " " << t.thystame
       << "\n";
    return ss.str();
}

void sendBct(int fd, int x, int y, const Tile &t)
{
    std::ostringstream ss;
    ss << "bct " << x << " " << y
       << " " << t.food
       << " " << t.linemate
       << " " << t.deraumere
       << " " << t.sibur
       << " " << t.mendiane
       << " " << t.phiras
       << " " << t.thystame
       << "\n";
    sendRaw(fd, ss.str());
}

void broadcastBct(int x, int y, const Tile &t, std::vector<Client> &clients)
{
    for (auto &c : clients)
        if (c.type == ClientType::GUI)
            sendBct(c.fd, x, y, t);
}

void broadcastPdi(int playerId, std::vector<Client> &clients)
{
    for (auto &c : clients)
        if (c.type == ClientType::GUI)
            sendRaw(c.fd, "pdi #" + std::to_string(playerId) + "\n");
}

void sendGui(Client &client, const Config &config, Map &map)
{
    sendRaw(client.fd, "msz " + std::to_string(config.width)
        + " " + std::to_string(config.height) + "\n");

    for (const auto &team : config.teamNames)
        sendRaw(client.fd, "tna " + team + "\n");

    sendRaw(client.fd, "sgt " + std::to_string(config.freq) + "\n");

    for (int y = 0; y < (int)config.height; y++)
        for (int x = 0; x < (int)config.width; x++)
            sendRaw(client.fd, formatBct(x, y, map));
}

void sendAiHandshake(int fd, const Config &config)
{
    sendRaw(fd, std::to_string(config.clientsNb) + "\n");
    sendRaw(fd, std::to_string(config.width) + " "
        + std::to_string(config.height) + "\n");
}

bool handleHandshake(Client &client, const std::string &line,
    const Config &config, Map &map)
{
    if (line == "GRAPHIC") {
        client.type = ClientType::GUI;
        std::cout << "  \033[36m\033[1m[GUI]\033[0m connected   fd=" << client.fd << "\n";
        sendGui(client, config, map);
        return true;
    }
    for (const auto &team : config.teamNames) {
        if (line == team) {
            client.type = ClientType::AI;
            std::cout << "  \033[33m\033[1m[AI]\033[0m  team=" << team << "   fd=" << client.fd << "\n";
            sendAiHandshake(client.fd, config);
            return true;
        }
    }
    std::cout << "  \033[31m\033[1m[?]\033[0m   unknown: " << line << "   fd=" << client.fd << "\n";
    sendRaw(client.fd, "ko\n");
    return false;
}

void sendPnw(const Player &p, std::vector<Client> &clients)
{
    for (auto &c : clients) {
        if (c.type == ClientType::GUI)
            sendRaw(c.fd, "pnw #" + std::to_string(p.id) + " "
                + std::to_string(p.x) + " " + std::to_string(p.y) + " "
                + std::to_string(p.orientation) + " " + std::to_string(p.level)
                + " " + p.teamName + "\n");
    }
}

static Player* findPlayer(int id, std::vector<Player> &players)
{
    for (auto &p : players) {
        if (p.id == id)
            return &p;
    }
    return nullptr;
}

void sendPpo(int fd, const Player &p)
{
    sendRaw(fd, "ppo #" + std::to_string(p.id) + " "
        + std::to_string(p.x) + " " + std::to_string(p.y) + " "
        + std::to_string(p.orientation) + "\n");
}

void sendPlv(int fd, const Player &p)
{
    sendRaw(fd, "plv #" + std::to_string(p.id) + " "
        + std::to_string(p.level) + "\n");
}

void sendPin(int fd, const Player &p)
{
    sendRaw(fd, "pin #" + std::to_string(p.id) + " "
        + std::to_string(p.x) + " " + std::to_string(p.y) + " "
        + std::to_string(p.inventory.food) + " "
        + std::to_string(p.inventory.linemate) + " "
        + std::to_string(p.inventory.deraumere) + " "
        + std::to_string(p.inventory.sibur) + " "
        + std::to_string(p.inventory.mendiane) + " "
        + std::to_string(p.inventory.phiras) + " "
        + std::to_string(p.inventory.thystame) + "\n");
}

void handleGuiCmd(Client &client, const std::string &line,
    std::vector<Player> &players, Config &config, Map &map)
{
    if (line == "sgt") {
        sendRaw(client.fd, "sgt " + std::to_string(config.freq) + "\n");
        return;
    }
    if (line == "msz") {
        sendRaw(client.fd, "msz " + std::to_string(config.width)
            + " " + std::to_string(config.height) + "\n");
        return;
    }
    if (line == "tna") {
        for (const auto &team : config.teamNames)
            sendRaw(client.fd, "tna " + team + "\n");
        return;
    }
    if (line == "mct") {
        for (int y = 0; y < (int)config.height; y++) {
            for (int x = 0; x < (int)config.width; x++) {
                const Tile &t = map.getTile(x, y);
                std::ostringstream ss;
                ss << "bct " << x << " " << y
                   << " " << t.food << " " << t.linemate << " " << t.deraumere
                   << " " << t.sibur << " " << t.mendiane << " " << t.phiras
                   << " " << t.thystame << "\n";
                sendRaw(client.fd, ss.str());
            }
        }
        return;
    }
    if (line.size() > 4 && line.substr(0, 4) == "sst ") {
        try {
            int freq = std::stoi(line.substr(4));
            if (freq > 0) {
                config.freq = static_cast<unsigned int>(freq);
                sendRaw(client.fd, "sst " + std::to_string(config.freq) + "\n");
            } else {
                sendRaw(client.fd, "sbp\n");
            }
        } catch (...) {
            sendRaw(client.fd, "sbp\n");
        }
        return;
    }
    if (line.size() > 4 && line.substr(0, 4) == "bct ") {
        std::istringstream ss(line.substr(4));
        int x, y;
        if (!(ss >> x >> y) || x < 0 || x >= (int)config.width
            || y < 0 || y >= (int)config.height) {
            sendRaw(client.fd, "sbp\n");
            return;
        }
        const Tile &t = map.getTile(x, y);
        std::ostringstream out;
        out << "bct " << x << " " << y
            << " " << t.food << " " << t.linemate << " " << t.deraumere
            << " " << t.sibur << " " << t.mendiane << " " << t.phiras
            << " " << t.thystame << "\n";
        sendRaw(client.fd, out.str());
        return;
    }
    if (line.size() >= 4 && (line.substr(0, 4) == "ppo " || line.substr(0, 4) == "plv "
        || line.substr(0, 4) == "pin ")) {
        if (line.size() < 6) { sendRaw(client.fd, "sbp\n"); return; }
        std::string idStr = line.substr(5);
        if (!idStr.empty() && idStr[0] == '#') idStr = idStr.substr(1);
        int id;
        try { id = std::stoi(idStr); } catch (...) { sendRaw(client.fd, "sbp\n"); return; }
        Player *p = findPlayer(id, players);
        if (!p) { sendRaw(client.fd, "sbp\n"); return; }
        if (line.substr(0, 4) == "ppo ") sendPpo(client.fd, *p);
        else if (line.substr(0, 4) == "plv ") sendPlv(client.fd, *p);
        else if (line.substr(0, 4) == "pin ") sendPin(client.fd, *p);
        return;
    }
    sendRaw(client.fd, "suc\n");
}

void SendInventory(int fd, const Player &p)
{
    sendRaw(fd, "[food " + std::to_string(p.inventory.food)
            + ", linemate " + std::to_string(p.inventory.linemate)
            + ", deraumere " + std::to_string(p.inventory.deraumere)
            + ", sibur " + std::to_string(p.inventory.sibur)
            + ", mendiane " + std::to_string(p.inventory.mendiane)
            + ", phiras " + std::to_string(p.inventory.phiras)
            + ", thystame " + std::to_string(p.inventory.thystame)
            + "]\n");
}

void SendConnect_nbr(int fd, const Player &p,
    std::vector<Player> &players, const Config &config)
{
    int count = 0;
    for (auto &pl : players) {
        if (pl.teamName == p.teamName)
            count++;
    }
    int remaining = config.clientsNb - count;
    sendRaw(fd, std::to_string(remaining) + "\n");
}

static int resourceIndex(const std::string &obj)
{
    static const char *names[] = {
        "food", "linemate", "deraumere", "sibur", "mendiane", "phiras", "thystame"
    };
    for (int i = 0; i < 7; i++)
        if (obj == names[i])
            return i;
    return -1;
}

void handleAiCmd(Client &client, const std::string &line,
    std::vector<Player> &players, const Config &config, Map &map,
    std::vector<Client> &clients, std::vector<Egg> &eggs, int &nextEggId)
{
    Player *p = nullptr;
    for (auto &pl : players) {
        if (pl.id == client.playerId) {
            p = &pl;
            break;
        }
    }
    if (!p)
        return;
    if (line == "Inventory") {
        SendInventory(client.fd, *p);
    } else if (line == "Connect_nbr") {
        SendConnect_nbr(client.fd, *p, players, config);
    } else if (line == "Forward") {
        sendRaw(client.fd, cmdForward(*p, map));
        for (auto &c : clients)
            if (c.type == ClientType::GUI)
                sendPpo(c.fd, *p);
    } else if (line == "Right") {
        sendRaw(client.fd, cmdRight(*p));
        for (auto &c : clients)
            if (c.type == ClientType::GUI)
                sendPpo(c.fd, *p);
    } else if (line == "Left") {
        sendRaw(client.fd, cmdLeft(*p));
        for (auto &c : clients)
            if (c.type == ClientType::GUI)
                sendPpo(c.fd, *p);
    } else if (line.substr(0, 5) == "Take ") {
        std::string obj = line.substr(5);
        std::string res = cmdTake(*p, map, obj);
        sendRaw(client.fd, res);
        if (res == "ok\n") {
            std::string bct = formatBct(p->x, p->y, map);
            for (auto &c : clients)
                if (c.type == ClientType::GUI) {
                    sendRaw(c.fd, "pgt #" + std::to_string(p->id) + " " + std::to_string(resourceIndex(obj)) + "\n");
                    sendRaw(c.fd, bct);
                    sendPin(c.fd, *p);
                }
        }
    } else if (line.substr(0, 4) == "Set ") {
        std::string obj = line.substr(4);
        std::string res = cmdSet(*p, map, obj);
        sendRaw(client.fd, res);
        if (res == "ok\n") {
            std::string bct = formatBct(p->x, p->y, map);
            for (auto &c : clients)
                if (c.type == ClientType::GUI) {
                    sendRaw(c.fd, "pdr #" + std::to_string(p->id) + " " + std::to_string(resourceIndex(obj)) + "\n");
                    sendRaw(c.fd, bct);
                    sendPin(c.fd, *p);
                }
        }
    } else if (line == "Look") {
        sendRaw(client.fd, cmdLook(*p, map, players));
    } else if (line.substr(0, 10) == "Broadcast ") {
        cmdBroadcast(*p, line.substr(10), players, map, clients);
        sendRaw(client.fd, "ok\n");
    } else if (line == "Eject") {
        sendRaw(client.fd, cmdEject(*p, players, map, clients, eggs));
    } else if (line == "Fork") {
        sendRaw(client.fd, cmdFork(*p, eggs, nextEggId, clients));
    } else {
        std::cout << "  \033[35m\033[1m[CMD]\033[0m unknown: " << line << "   fd=" << client.fd << "\n";
    }
}