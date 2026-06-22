/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** TileInfo.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "GameState.hpp"
#include "Item.hpp"

static constexpr float PAD    = 8.f;
static constexpr float W      = 160.f;
static constexpr float LINE_H = 20.f;

struct ResourceEntry {
    const char          *name;
    const sf::Texture *(* getter)();
    int Tile::*          field;
};

void drawTileInfo(sf::RenderWindow &window, const GameState &state, const sf::Font &font);
