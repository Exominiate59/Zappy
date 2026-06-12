/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Frequency.cpp
*/

#include "Frequency.hpp"
#include "Layout.hpp"
#include <sstream>

void drawFrequency(sf::RenderWindow &window, const sf::Font &font, const GameState &state)
{
    const float winW   = static_cast<float>(window.getSize().x);
    const float panelX = winW - SIDE_PANEL_W;

    std::ostringstream ss;
    ss << "f: " << state.timeUnit;

    sf::Text text(font, ss.str(), 18);
    text.setFillColor(sf::Color(180, 180, 200));
    text.setPosition(sf::Vector2f(panelX + 12.f, 42.f));
    window.draw(text);
}
