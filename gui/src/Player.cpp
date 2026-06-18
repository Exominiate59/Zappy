/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Player.cpp
*/

#include <algorithm>
#include <vector>
#include "Player.hpp"
#include "Layout.hpp"

static const std::vector<sf::Color> TEAM_COLORS = {
    sf::Color(220, 80,  80),
    sf::Color(80,  120, 220),
    sf::Color(220, 180, 50),
    sf::Color(80,  200, 120),
    sf::Color(180, 80,  220),
    sf::Color(220, 130, 50),
};

void drawPlayers(sf::RenderWindow &window, const GameState &state)
{
    if (state.width == 0 || state.height == 0)
        return;

    const float mapW   = static_cast<float>(window.getSize().x) - SIDE_PANEL_W;
    const float tileW  = mapW / state.width;
    const float tileH  = static_cast<float>(window.getSize().y) / state.height;
    const float radius = std::min(tileW, tileH) / 3.f;

    for (const auto &[id, player] : state.players) {
        const float cx = player.x * tileW + tileW / 2.f;
        const float cy = player.y * tileH + tileH / 2.f;

        sf::Color color = sf::Color(200, 200, 200);
        for (std::size_t i = 0; i < state.teams.size(); i++) {
            if (state.teams[i] == player.team) {
                color = TEAM_COLORS[i % TEAM_COLORS.size()];
                break;
            }
        }

        sf::CircleShape circle(radius);
        circle.setFillColor(color);
        circle.setOutlineThickness(2.f);
        circle.setOutlineColor(sf::Color::White);
        circle.setOrigin(sf::Vector2f(radius, radius));
        circle.setPosition(sf::Vector2f(cx, cy));
        window.draw(circle);
    }
}

void drawLevelPlayers(sf::RenderWindow &window, const GameState &state,
    const sf::Font &font)
{
    if (state.width == 0 || state.height == 0)
        return;

    const float mapW  = static_cast<float>(window.getSize().x) - SIDE_PANEL_W;
    const float tileW = mapW / state.width;
    const float tileH = static_cast<float>(window.getSize().y) / state.height;

    for (const auto &[id, player] : state.players) {
        const float cx = player.x * tileW + tileW / 2.f;
        const float cy = player.y * tileH + tileH / 2.f;

        sf::Text text(font, std::to_string(player.level), 12);
        text.setFillColor(sf::Color::White);
        text.setOutlineColor(sf::Color::Black);
        text.setOutlineThickness(1.f);
        const sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(sf::Vector2f(bounds.size.x / 2.f, bounds.size.y / 2.f));
        text.setPosition(sf::Vector2f(cx, cy));
        window.draw(text);
    }
}
