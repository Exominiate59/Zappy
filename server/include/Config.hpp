/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** server.hpp
*/

#pragma once

#include <string>
#include <vector>

struct Config {
    unsigned short port = 4242;
    unsigned int width = 10;
    unsigned int height = 10;
    std::vector<std::string> teamNames = {"team1", "team2"};
    unsigned int clientsNb = 3;
    unsigned int freq = 100;
    bool helpRequested = false;
};