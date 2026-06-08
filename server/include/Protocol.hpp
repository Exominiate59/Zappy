/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Protocol.hpp
*/

#pragma once

#include <string>
#include "Config.hpp"
#include "Map.hpp"

struct Client;

void sendRaw(int fd, const std::string &msg);
void sendWelcome(int fd);
void sendGui(Client &client, const Config &config, Map &map);
void sendAiHandshake(int fd, const Config &config);
void handleHandshake(Client &client, const std::string &line,
    const Config &config, Map &map);
