/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** MapInfo.cpp
*/

#include "MapInfo.hpp"
#include "Layout.hpp"
#include <sstream>
#include <array>
#include <string>

void drawMapInfo(sf::RenderWindow &window, const GameState &state, const sf::Font &font, float startY)
{
    const float panelX = static_cast<float>(window.getSize().x) - SIDE_PANEL_W;
    const float startX = panelX + 8.f;
    const float lineH  = 16.f;
    float y = startY + 10.f;

    sf::Text title(font, "Map", 13);
    title.setFillColor(sf::Color(180, 180, 200));
    title.setPosition(sf::Vector2f(startX, y));
    window.draw(title);
    y += lineH + 2.f;

    std::array<std::string, 4> lines;
    {
        std::ostringstream ss;
        ss << "Taille : " << state.width << "x" << state.height;
        lines[0] = ss.str();
    }
    {
        std::ostringstream ss;
        ss << "Joueurs : " << state.players.size();
        lines[1] = ss.str();
    }
    {
        std::ostringstream ss;
        ss << "Oeufs : " << state.eggs.size();
        lines[2] = ss.str();
    }
    {
        std::ostringstream ss;
        ss << "Equipes : " << state.teams.size();
        lines[3] = ss.str();
    }

    for (const auto &line : lines) {
        sf::Text text(font, line, 11);
        text.setFillColor(sf::Color::White);
        text.setPosition(sf::Vector2f(startX, y));
        window.draw(text);
        y += lineH;
    }
}
