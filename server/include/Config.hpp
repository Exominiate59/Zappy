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
    unsigned short port;
    unsigned int width;
    unsigned int height;
    std::vector<std::string> teamNames;
    unsigned int clientsNb;
    unsigned int freq = 100;
};