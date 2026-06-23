/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** TileInfo.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include "GameState.hpp"
#include "Item.hpp"
#include "InventoryView.hpp"

static constexpr float PAD    = 8.f;
static constexpr float W      = 200.f;
static constexpr float LINE_H = 20.f;

struct ResourceEntry {
    const char          *name;
    const sf::Texture *(* getter)();
    int Tile::*          field;
};

class TileInfo {
public:
    explicit TileInfo(const sf::Font &font);

    void draw(sf::RenderWindow &window, const GameState &state) const;

private:
    static constexpr std::array<ResourceEntry, 7> RESOURCES = {{
        { "Nourriture", getHealTexture,          &Tile::food      },
        { "Linemate",   getPotionTexture,        &Tile::linemate  },
        { "Deraumere",  getSwordTexture,         &Tile::deraumere },
        { "Sibur",      getPickaxeTexture,       &Tile::sibur     },
        { "Mendiane",   getPickaxeVampireTexture, &Tile::mendiane },
        { "Phiras",     getBotrkTexture,         &Tile::phiras    },
        { "Thystame",   getInfinitySwordTexture, &Tile::thystame  },
    }};

    const sf::Font &_font;
    InventoryView _inventory;
};
