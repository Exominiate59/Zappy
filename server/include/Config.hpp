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
    unsigned short port = 0;
    unsigned int width = 0;
    unsigned int height = 0;
    std::vector<std::string> teamNames;
    unsigned int clientsNb = 0;
    unsigned int freq = 100;
};