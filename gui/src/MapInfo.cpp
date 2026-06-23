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

MapInfo::MapInfo(const sf::Font &font)
    : _font(font)
{
}

void MapInfo::draw(sf::RenderWindow &window, const GameState &state) const
{
    const float panelX  = static_cast<float>(window.getSize().x) - SIDE_PANEL_W;
    const float winH    = static_cast<float>(window.getSize().y);
    const float startX  = panelX + 8.f;
    const float lineH   = 16.f;
    const float infoH   = lineH + 4 * lineH + 8.f;
    const float rowH    = 18.f;
    const float totalH  = 7 * rowH + 20.f;
    const float btnH    = 24.f + 12.f;
    const float camH    = 5 * rowH + 20.f + btnH;
    const float legendY = winH - camH - totalH + 16.f;

    float y = legendY - infoH - 8.f;

    sf::Text title(_font, "Map", 13);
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
        sf::Text text(_font, line, 11);
        text.setFillColor(sf::Color::White);
        text.setPosition(sf::Vector2f(startX, y));
        window.draw(text);
        y += lineH;
    }
}
