/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Commands.hpp
*/

#pragma once

#include "Player.hpp"
#include "Map.hpp"
#include <string>

std::string cmdForward(Player &player, Map &map);
std::string cmdRight(Player &player);
std::string cmdLeft(Player &player);