/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Team.hpp
*/


#pragma once

#include "GameState.hpp"
#include <SFML/Graphics.hpp>


float drawTeams(sf::RenderWindow &window, const GameState &state, const sf::Font &font);
void drawTimer(sf::RenderWindow &window, const sf::Font &font, float elapsed);

