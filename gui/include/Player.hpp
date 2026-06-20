/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Player.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "GameState.hpp"

void drawPlayers(sf::RenderWindow &window, const GameState &state);
void drawPlayerCountBadges(sf::RenderWindow &window, const GameState &state, const sf::Font &font);
void drawLevelPlayers(sf::RenderWindow &window, const GameState &state,
    const sf::Font &font);
