/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Team.cpp
*/

#include "Team.hpp"
#include "PlayerList.hpp"
#include "Layout.hpp"
#include <sstream>

static const std::vector<sf::Color> TEAM_COLORS = {
    sf::Color(220, 80, 80),   sf::Color(80, 120, 220),
    sf::Color(220, 180, 50),  sf::Color(80, 200, 120),
    sf::Color(180, 80, 220),  sf::Color(220, 130, 50),
};

float drawTeams(sf::RenderWindow &window, const GameState &state, const sf::Font &font)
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
        return 0.f;

    sf::Text title(font, "Teams", 13);
    title.setFillColor(sf::Color(180, 180, 200));
    title.setPosition(sf::Vector2f(panelX + 12.f, 80.f));
    window.draw(title);

    const float boxSize  = 14.f;
    const float teamRowH = 26.f;
    float y = 100.f;

    for (std::size_t i = 0; i < state.teams.size(); i++) {
        const std::string &teamName = state.teams[i];
        sf::Color color = TEAM_COLORS[i % TEAM_COLORS.size()];

        sf::RectangleShape box(sf::Vector2f(boxSize, boxSize));
        box.setFillColor(color);
        box.setPosition(sf::Vector2f(panelX + 12.f, y + (teamRowH - boxSize) / 2.f));
        window.draw(box);

        int maxLvl = getTeamMaxLevel(state, teamName);
        std::ostringstream label;
        label << teamName << "  " << maxLvl << "/8";

        sf::Text teamText(font, label.str(), 13);
        teamText.setFillColor(sf::Color::White);
        teamText.setPosition(sf::Vector2f(panelX + 12.f + boxSize + 6.f, y + (teamRowH - 13.f) / 2.f));
        window.draw(teamText);

        y += teamRowH;
        drawTeamPlayers(window, state, font, teamName, color, panelX, y);
    }
    return y;
}
