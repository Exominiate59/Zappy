/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Map.cpp
*/

#include "Map.hpp"

void drawMap(sf::RenderWindow &window, const GameState &state)
{
    if (state.width == 0 || state.height == 0)
        return;

    const float tileW = static_cast<float>(window.getSize().x) / state.width;
    const float tileH = static_cast<float>(window.getSize().y) / state.height;

    for (int y = 0; y < state.height; y++) {
        for (int x = 0; x < state.width; x++) {
            const Tile &tile = state.map[y][x];

            sf::RectangleShape rect(sf::Vector2f(tileW - 2.f, tileH - 2.f));
            rect.setPosition(sf::Vector2f(x * tileW + 1.f, y * tileH + 1.f));

            if (tile.food > 0)
                rect.setFillColor(sf::Color(60, 120, 60));
            else
                rect.setFillColor(sf::Color(50, 50, 70));

            window.draw(rect);
        }
    }
}
