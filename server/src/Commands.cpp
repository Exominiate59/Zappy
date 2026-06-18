/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Commands.cpp
*/

#include "../include/Commands.hpp"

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