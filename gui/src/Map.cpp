/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Map.cpp
*/

#include <algorithm>
#include <vector>
#include "Map.hpp"
#include "Layout.hpp"
#include "Item.hpp"

static void drawResources(sf::RenderWindow &window, const Tile &tile,
    float tileX, float tileY, float tileW, float tileH)
{
    const float dotSize = std::min(tileW, tileH) / 4.f;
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
    const sf::Texture *textures[7] = {
        getHealTexture(), getPotionTexture(), getSwordTexture(),
        getPickaxeTexture(), getPickaxeVampireTexture(), getBotrkTexture(), getInfinitySwordTexture()
    };

    int col = 0, row = 0;
    for (int i = 0; i < 7; i++) {
        if (quantities[i] <= 0)
            continue;
        const float px = tileX + 3.f + col * (dotSize + 2.f);
        const float py = tileY + 3.f + row * (dotSize + 2.f);

        if (textures[i]) {
            sf::Sprite sprite(*textures[i]);
            auto size = textures[i]->getSize();
            sprite.setScale(sf::Vector2f(dotSize / size.x, dotSize / size.y));
            sprite.setPosition(sf::Vector2f(px, py));
            window.draw(sprite);
        } else {
            sf::RectangleShape dot(sf::Vector2f(dotSize, dotSize));
            dot.setFillColor(colors[i]);
            dot.setPosition(sf::Vector2f(px, py));
            window.draw(dot);
        }
        col++;
        if (col >= 3) { col = 0; row++; }
    }
}

void Map::draw(sf::RenderWindow &window, const GameState &state) const
{
    if (state.width == 0 || state.height == 0)
        return;

    const float mapW  = static_cast<float>(window.getSize().x) - SIDE_PANEL_W;
    const float tileW = mapW / state.width;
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
