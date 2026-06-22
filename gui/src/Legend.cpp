/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Legend.cpp
*/

#include "Legend.hpp"
#include "Item.hpp"
#include "Layout.hpp"
#include <array>
#include <string>
#include <sstream>

Legend::Legend(const sf::Font &font)
    : _font(font)
{
}

void Legend::draw(sf::RenderWindow &window, const GameState &state) const
{
    static const std::array<std::string, 7> names = {
        "food", "linemate", "deraumere", "sibur",
        "mendiane", "phiras", "thystame"
    };
    static const std::array<int Tile::*, 7> fields = {
        &Tile::food, &Tile::linemate, &Tile::deraumere, &Tile::sibur,
        &Tile::mendiane, &Tile::phiras, &Tile::thystame
    };
    static const std::array<const sf::Texture *(*)(), 7> getters = {
        getHealTexture, getPotionTexture, getSwordTexture,
        getPickaxeTexture, getPickaxeVampireTexture,
        getBotrkTexture, getInfinitySwordTexture
    };
    static const std::array<sf::Color, 7> fallbacks = {
        sf::Color(80,  200, 80),
        sf::Color(240, 220, 50),
        sf::Color(240, 140, 40),
        sf::Color(160, 80,  220),
        sf::Color(60,  210, 210),
        sf::Color(240, 100, 160),
        sf::Color(220, 220, 220),
    };

    const float winW    = static_cast<float>(window.getSize().x);
    const float winH    = static_cast<float>(window.getSize().y);
    const float panelX  = winW - SIDE_PANEL_W;
    const float iconSize = 14.f;
    const float rowH    = 18.f;
    const float totalH  = 7 * rowH + 20.f;

    const float btnH    = 24.f + 12.f;
    const float camH    = 5 * rowH + 20.f + btnH;
    const float startY  = winH - camH - totalH + 16.f;
    const float startX  = panelX + 8.f;

    sf::Text title(_font, "Ressources :", 12);
    title.setFillColor(sf::Color(180, 180, 200));
    title.setPosition(sf::Vector2f(startX, startY));
    window.draw(title);

    for (std::size_t i = 0; i < 7; i++) {
        const float py = startY + 16.f + i * rowH;
        const sf::Texture *tex = getters[i]();

        if (tex) {
            sf::Sprite sprite(*tex);
            auto size = tex->getSize();
            sprite.setScale(sf::Vector2f(iconSize / size.x, iconSize / size.y));
            sprite.setPosition(sf::Vector2f(startX, py));
            window.draw(sprite);
        } else {
            sf::RectangleShape dot(sf::Vector2f(iconSize, iconSize));
            dot.setFillColor(fallbacks[i]);
            dot.setPosition(sf::Vector2f(startX, py));
            window.draw(dot);
        }

        int total = 0;
        for (const auto &row : state.map)
            for (const auto &tile : row)
                total += tile.*fields[i];

        std::ostringstream label;
        label << names[i] << " x" << total;
        sf::Text labelText(_font, label.str(), 11);
        labelText.setFillColor(sf::Color::White);
        labelText.setPosition(sf::Vector2f(startX + iconSize + 6.f, py + 1.f));
        window.draw(labelText);
    }
}
