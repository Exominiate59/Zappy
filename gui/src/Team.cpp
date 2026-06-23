/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Team.cpp
*/

#include "Team.hpp"
#include "Layout.hpp"
#include <sstream>

Team::Team(const sf::Font &font)
    : _font(font),
      _colors{
          sf::Color(220, 80, 80),   sf::Color(80, 120, 220),
          sf::Color(220, 180, 50),  sf::Color(80, 200, 120),
          sf::Color(180, 80, 220),  sf::Color(220, 130, 50),
      },
      _inventory(font)
{
}

std::array<int, 7> Team::teamInventory(const GameState &state,
    const std::string &teamName) const
{
    std::array<int, 7> total = {};
    for (const auto &[id, p] : state.players)
        if (p.team == teamName)
            for (int i = 0; i < 7; i++)
                total[i] += p.inventory[i];
    return total;
}

int Team::getMaxLevel(const GameState &state, const std::string &teamName) const
{
    int maxLvl = 0;
    for (const auto &[id, p] : state.players)
        if (p.team == teamName && p.level > maxLvl)
            maxLvl = p.level;
    return maxLvl;
}

void Team::drawPlayers(sf::RenderWindow &window, const GameState &state,
    const std::string &teamName, sf::Color color, float panelX, float &y) const
{
    for (const auto &[id, p] : state.players) {
        if (p.team != teamName)
            continue;
        std::ostringstream ss;
        ss << "  #" << id << " (" << p.team << ")  lvl " << p.level;
        sf::Text text(_font, ss.str(), 11);
        text.setFillColor(color);
        text.setPosition(sf::Vector2f(panelX + 14.f, y));
        window.draw(text);
        y += 18.f;
    }
}

void Team::draw(sf::RenderWindow &window, const GameState &state) const
{
    const float winW   = static_cast<float>(window.getSize().x);
    const float winH   = static_cast<float>(window.getSize().y);
    const float panelX = winW - SIDE_PANEL_W;

    sf::RectangleShape bg(sf::Vector2f(SIDE_PANEL_W, winH));
    bg.setFillColor(sf::Color(15, 15, 25, 230));
    bg.setPosition(sf::Vector2f(panelX, 0.f));
    window.draw(bg);

    sf::RectangleShape sep(sf::Vector2f(1.f, winH));
    sep.setFillColor(sf::Color(80, 80, 100, 200));
    sep.setPosition(sf::Vector2f(panelX, 0.f));
    window.draw(sep);

    if (state.teams.empty())
        return;

    sf::Text title(_font, "Teams", 13);
    title.setFillColor(sf::Color(180, 180, 200));
    title.setPosition(sf::Vector2f(panelX + 12.f, 80.f));
    window.draw(title);

    const float boxSize  = 14.f;
    const float teamRowH = 26.f;
    float y = 100.f;

    for (std::size_t i = 0; i < state.teams.size(); i++) {
        const std::string &teamName = state.teams[i];
        sf::Color color = _colors[i % _colors.size()];

        sf::RectangleShape box(sf::Vector2f(boxSize, boxSize));
        box.setFillColor(color);
        box.setPosition(sf::Vector2f(panelX + 12.f, y + (teamRowH - boxSize) / 2.f));
        window.draw(box);

        std::ostringstream label;
        label << teamName << "  " << getMaxLevel(state, teamName) << "/8";

        sf::Text teamText(_font, label.str(), 13);
        teamText.setFillColor(sf::Color::White);
        teamText.setPosition(sf::Vector2f(panelX + 12.f + boxSize + 6.f,
            y + (teamRowH - 13.f) / 2.f));
        window.draw(teamText);

        y += teamRowH;
        drawPlayers(window, state, teamName, color, panelX, y);
        y += _inventory.draw(window, teamInventory(state, teamName),
            panelX + 14.f, y, SIDE_PANEL_W - 22.f, true) + 4.f;
    }
}
