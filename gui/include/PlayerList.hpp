/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** PlayerList.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "GameState.hpp"

static constexpr float PLAYER_ROW_H = 18.f;

void drawTeamPlayers(sf::RenderWindow &window, const GameState &state,
    const sf::Font &font, const std::string &teamName,
    sf::Color color, float panelX, float &y);

int getTeamMaxLevel(const GameState &state, const std::string &teamName);
