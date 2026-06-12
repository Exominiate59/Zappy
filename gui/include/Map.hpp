/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Map.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "GameState.hpp"

void drawMap(sf::RenderWindow &window, const GameState &state);
void drawEggs(sf::RenderWindow &window, const GameState &state);
void drawPlayers(sf::RenderWindow &window, const GameState &state);
