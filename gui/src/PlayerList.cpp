/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** PlayerList.cpp
*/

#include "PlayerList.hpp"
#include "Layout.hpp"
#include <sstream>

static constexpr float PLAYER_ROW_H = 18.f;

int getTeamMaxLevel(const GameState &state, const std::string &teamName)
{
    int maxLvl = 0;
    for (const auto &[id, p] : state.players)
        if (p.team == teamName && p.level > maxLvl)
            maxLvl = p.level;
    return maxLvl;
}

void drawTeamPlayers(sf::RenderWindow &window, const GameState &state,
    const sf::Font &font, const std::string &teamName,
    sf::Color color, float panelX, float &y)
{
    for (const auto &[id, p] : state.players) {
        if (p.team != teamName)
            continue;
        std::ostringstream ss;
        ss << "  #" << id << " (" << p.team << ")  lvl " << p.level;
        sf::Text text(font, ss.str(), 11);
        text.setFillColor(color);
        text.setPosition(sf::Vector2f(panelX + 14.f, y));
        window.draw(text);
        y += PLAYER_ROW_H;
    }
}
