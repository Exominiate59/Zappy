/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** TileInfo.cpp
*/

#include "TileInfo.hpp"
#include <array>
#include <string>
#include <sstream>

static const std::array<ResourceEntry, 7> RESOURCES = {{
    { "Nourriture",  getHealTexture,             &Tile::food      },
    { "Linemate",    getPotionTexture,            &Tile::linemate  },
    { "Deraumere",   getSwordTexture,             &Tile::deraumere },
    { "Sibur",       getPickaxeTexture,           &Tile::sibur     },
    { "Mendiane",    getPickaxeVampireTexture,    &Tile::mendiane  },
    { "Phiras",      getBotrkTexture,             &Tile::phiras    },
    { "Thystame",    getInfinitySwordTexture,     &Tile::thystame  },
}};

void drawTileInfo(sf::RenderWindow &window, const GameState &state, const sf::Font &font)
{
    if (!state.selectedTile)
        return;
    // on check si coordonne sont valides par rapport a la taille de la map
    const auto [tx, ty] = *state.selectedTile;
    if (ty < 0 || ty >= static_cast<int>(state.map.size()))
        return;
    if (tx < 0 || tx >= static_cast<int>(state.map[ty].size()))
        return;

    const Tile &tile = state.map[ty][tx];

    
    int playerCount = 0;
    for (const auto &[id, p] : state.players)
        if (p.x == tx && p.y == ty)
            playerCount++;

    const int lineCount = 2 + 7 + (playerCount > 0 ? 1 : 0);
    const float h = PAD * 2 + lineCount * LINE_H;

    sf::RectangleShape bg(sf::Vector2f(W, h));
    bg.setFillColor(sf::Color(30, 30, 30, 210));
    bg.setOutlineColor(sf::Color(100, 100, 100));
    bg.setOutlineThickness(1.f);
    bg.setPosition(sf::Vector2f(PAD, PAD));
    window.draw(bg);

    float y = PAD * 2;

    std::ostringstream title;
    title << "Case (" << tx << ", " << ty << ")";
    sf::Text titleText(font, title.str(), 13);
    titleText.setFillColor(sf::Color::White);
    titleText.setStyle(sf::Text::Bold);
    titleText.setPosition(sf::Vector2f(PAD * 2, y));
    window.draw(titleText);
    y += LINE_H;

    sf::RectangleShape sep(sf::Vector2f(W - PAD * 2, 1.f));
    sep.setFillColor(sf::Color(100, 100, 100));
    sep.setPosition(sf::Vector2f(PAD * 2, y));
    window.draw(sep);
    y += LINE_H * 0.5f;

    for (const auto &res : RESOURCES) {
        int count = tile.*res.field;

        const sf::Texture *tex = res.getter();
        if (tex) {
            sf::Sprite icon(*tex);
            const sf::Vector2u sz = tex->getSize();
            const float scale = 14.f / std::max(sz.x, sz.y);
            icon.setScale(sf::Vector2f(scale, scale));
            icon.setPosition(sf::Vector2f(PAD * 2, y + 2.f));
            window.draw(icon);
        }

        std::ostringstream line;
        line << res.name << ": " << count;
        sf::Text text(font, line.str(), 12);
        text.setFillColor(count > 0 ? sf::Color::White : sf::Color(120, 120, 120));
        text.setPosition(sf::Vector2f(PAD * 2 + 18.f, y));
        window.draw(text);
        y += LINE_H;
    }

    if (playerCount > 0) {
        std::ostringstream pl;
        pl << "Joueurs: " << playerCount;
        sf::Text pText(font, pl.str(), 12);
        pText.setFillColor(sf::Color(180, 220, 255));
        pText.setPosition(sf::Vector2f(PAD * 2, y));
        window.draw(pText);
    }
}
