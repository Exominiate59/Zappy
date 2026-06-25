/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Legend.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "GameState.hpp"

class Legend {
public:
    explicit Legend(const sf::Font &font);

    float drawContent(sf::RenderWindow &window, const GameState &state,
        float x, float y, float width) const;

private:
    const sf::Font &_font;
};
