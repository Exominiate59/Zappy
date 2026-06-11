/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Map.cpp
*/

#include <algorithm>
#include <vector>
#include "Map.hpp"

static const std::vector<sf::Color> TEAM_COLORS = {
    sf::Color(220, 80,  80),
    sf::Color(80,  120, 220),
    sf::Color(220, 180, 50),
    sf::Color(80,  200, 120),
    sf::Color(180, 80,  220),
    sf::Color(220, 130, 50),
};

static void drawResources(sf::RenderWindow &window, const Tile &tile,
    float tileX, float tileY, float tileW, float tileH)
{
    const float dotSize = std::min(tileW, tileH) / 6.f;
    const sf::Color colors[7] = {
        sf::Color(80,  200, 80),   
        sf::Color(240, 220, 50),  
        sf::Color(240, 140, 40),   
        sf::Color(160, 80,  220),  
        sf::Color(60,  210, 210),  
        sf::Color(240, 100, 160),  
        sf::Color(220, 220, 220),  
    };
    const int quantities[7] = {
        tile.food, tile.linemate, tile.deraumere, tile.sibur,
        tile.mendiane, tile.phiras, tile.thystame
    };

    int col = 0, row = 0;
    for (int i = 0; i < 7; i++) {
        if (quantities[i] <= 0)
            continue;
        sf::RectangleShape dot(sf::Vector2f(dotSize, dotSize));
        dot.setFillColor(colors[i]);
        dot.setPosition(sf::Vector2f(
            tileX + 3.f + col * (dotSize + 2.f),
            tileY + 3.f + row * (dotSize + 2.f)
        ));
        window.draw(dot);
        col++;
        if (col >= 3) { col = 0; row++; }
    }
}

void drawEggs(sf::RenderWindow &window, const GameState &state)
{
    if (state.width == 0 || state.height == 0)
        return;

    const float tileW  = static_cast<float>(window.getSize().x) / state.width;
    const float tileH  = static_cast<float>(window.getSize().y) / state.height;
    const float radius = std::min(tileW, tileH) / 5.f;

    for (const auto &[id, egg] : state.eggs) {
        const float cx = egg.x * tileW + tileW / 2.f;
        const float cy = egg.y * tileH + tileH / 2.f;

        sf::CircleShape shape(radius, 8);
        shape.setFillColor(sf::Color(240, 230, 180));
        shape.setOutlineThickness(1.5f);
        shape.setOutlineColor(sf::Color(180, 160, 80));
        shape.setOrigin(sf::Vector2f(radius, radius));
        shape.setPosition(sf::Vector2f(cx, cy));
        window.draw(shape);
    }
}

void drawPlayers(sf::RenderWindow &window, const GameState &state)
{
    if (state.width == 0 || state.height == 0)
        return;

    const float tileW = static_cast<float>(window.getSize().x) / state.width;
    const float tileH = static_cast<float>(window.getSize().y) / state.height;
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

void drawMap(sf::RenderWindow &window, const GameState &state)
{
    if (state.width == 0 || state.height == 0)
        return;

    const float tileW = static_cast<float>(window.getSize().x) / state.width;
    const float tileH = static_cast<float>(window.getSize().y) / state.height;

    for (int y = 0; y < state.height; y++) {
        for (int x = 0; x < state.width; x++) {
            const Tile &tile = state.map[y][x];
            const float px = x * tileW + 1.f;
            const float py = y * tileH + 1.f;

            sf::RectangleShape rect(sf::Vector2f(tileW - 2.f, tileH - 2.f));
            rect.setPosition(sf::Vector2f(px, py));
            rect.setFillColor(sf::Color(45, 45, 60));
            window.draw(rect);

            drawResources(window, tile, px, py, tileW, tileH);
        }
    }
}

