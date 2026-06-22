/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Eggs.cpp
*/

#include <algorithm>
#include "Eggs.hpp"
#include "Layout.hpp"

void Eggs::draw(sf::RenderWindow &window, const GameState &state) const
{
    if (state.width == 0 || state.height == 0)
        return;

    const float mapW   = static_cast<float>(window.getSize().x) - SIDE_PANEL_W;
    const float tileW  = mapW / state.width;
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
