/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Client.hpp
*/

#pragma once

#include <string>

struct ClientInfo {
    int fd;
    bool authenticated = false;
    bool isGraphic = false;
    std::string teamName;
    std::string buffer;
};