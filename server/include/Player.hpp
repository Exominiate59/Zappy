/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Player.hpp
*/

#pragma once

#include <string>

enum Orientation {
    NORTH = 1, 
    EAST = 2, 
    SOUTH = 3, 
    WEST = 4 
};

struct Inventory {
    int food = 10;
    int linemate = 0;
    int deraumere = 0;
    int sibur = 0;
    int mendiane = 0;
    int phiras = 0;
    int thystame = 0;
};

struct Player {
    int id;
    int fd;
    int x;
    int y;
    Orientation orientation;
    int level = 1;
    std::string teamName;
    Inventory inventory;
    int foodTicks = 126;
    bool frozen = false;
};