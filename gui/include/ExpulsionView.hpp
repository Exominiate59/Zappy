/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** ExpulsionView.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "GameState.hpp"

class ExpulsionView {
public:
    void draw(sf::RenderWindow &window, GameState &state, float dt) const;

private:
    static constexpr float DURATION = 0.5f;
};
