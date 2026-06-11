/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Parser.cpp
*/

#include "Parser.hpp"

void Parser::feed(const std::string &data, GameState &state)
{
    _buffer += data;

    std::size_t pos;
    while ((pos = _buffer.find('\n')) != std::string::npos) {
        std::string line = _buffer.substr(0, pos);
        _buffer.erase(0, pos + 1);
        if (!line.empty())
            parseLine(line, state);
    }
}

void Parser::parseLine(const std::string &line, GameState &state)
{
    std::istringstream ss(line);
    std::string cmd;
    ss >> cmd;

    if      (cmd == "msz") parseMsz(ss, state);
    else if (cmd == "bct") parseBct(ss, state);
    else if (cmd == "tna") parseTna(ss, state);
    else if (cmd == "pnw") parsePnw(ss, state);
    else if (cmd == "ppo") parsePpo(ss, state);
    else if (cmd == "plv") parsePlv(ss, state);
    else if (cmd == "pdi") parsePdi(ss, state);
    else if (cmd == "enw") parseEnw(ss, state);
    else if (cmd == "ebo") parseEbo(ss, state);
    else if (cmd == "edi") parseEdi(ss, state);
    else if (cmd == "sgt") parseSgt(ss, state);
    else if (cmd == "sst") parseSst(ss, state);
    else if (cmd == "seg") parseSeg(ss, state);
}

void Parser::parseMsz(std::istringstream &ss, GameState &state)
{
    ss >> state.width >> state.height;
    state.map.assign(state.height, std::vector<Tile>(state.width));
}

void Parser::parseBct(std::istringstream &ss, GameState &state)
{
    int x, y;
    ss >> x >> y;
    ss >> state.map[y][x].food
       >> state.map[y][x].linemate
       >> state.map[y][x].deraumere
       >> state.map[y][x].sibur
       >> state.map[y][x].mendiane
       >> state.map[y][x].phiras
       >> state.map[y][x].thystame;
}

void Parser::parseTna(std::istringstream &ss, GameState &state)
{
    std::string name;
    ss >> name;
    state.teams.push_back(name);
}

void Parser::parsePnw(std::istringstream &ss, GameState &state)
{
    std::string sid;
    Player p;
    ss >> sid >> p.x >> p.y >> p.orientation >> p.level >> p.team;
    p.id = std::stoi(sid.substr(1));
    state.players[p.id] = p;
}

void Parser::parsePpo(std::istringstream &ss, GameState &state)
{
    std::string sid;
    int x, y, o;
    ss >> sid >> x >> y >> o;
    int id = std::stoi(sid.substr(1));
    if (state.players.count(id)) {
        state.players[id].x = x;
        state.players[id].y = y;
        state.players[id].orientation = o;
    }
}

void Parser::parsePlv(std::istringstream &ss, GameState &state)
{
    std::string sid;
    int level;
    ss >> sid >> level;
    int id = std::stoi(sid.substr(1));
    if (state.players.count(id))
        state.players[id].level = level;
}

void Parser::parsePdi(std::istringstream &ss, GameState &state)
{
    std::string sid;
    ss >> sid;
    state.players.erase(std::stoi(sid.substr(1)));
}

void Parser::parseEnw(std::istringstream &ss, GameState &state)
{
    std::string seid, snid;
    Egg e;
    ss >> seid >> snid >> e.x >> e.y;
    e.id = std::stoi(seid.substr(1));
    e.playerId = std::stoi(snid.substr(1));
    state.eggs[e.id] = e;
}

void Parser::parseEbo(std::istringstream &ss, GameState &state)
{
    std::string seid;
    ss >> seid;
    state.eggs.erase(std::stoi(seid.substr(1)));
}

void Parser::parseEdi(std::istringstream &ss, GameState &state)
{
    std::string seid;
    ss >> seid;
    state.eggs.erase(std::stoi(seid.substr(1)));
}

void Parser::parseSgt(std::istringstream &ss, GameState &state)
{
    ss >> state.timeUnit;
}

void Parser::parseSst(std::istringstream &ss, GameState &state)
{
    ss >> state.timeUnit;
}

void Parser::parseSeg(std::istringstream &ss, GameState &state)
{
    (void)ss;
    (void)state;
}
