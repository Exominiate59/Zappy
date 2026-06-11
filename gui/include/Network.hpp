/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Network.hpp
*/

#pragma once

#include <SFML/Network.hpp>
#include "Args.hpp"
#include "GameState.hpp"
#include "Parser.hpp"

sf::TcpSocket *connectToServer(const Args &args);
void handshake(sf::TcpSocket &socket);
void readServer(sf::TcpSocket &socket, Parser &parser, GameState &state);
