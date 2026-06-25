/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** SidePanel.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <string>
#include "GameState.hpp"
#include "Team.hpp"
#include "MapInfo.hpp"
#include "Legend.hpp"

class SidePanel {
public:
    explicit SidePanel(const sf::Font &font);

    void draw(sf::RenderWindow &window, const GameState &state,
        const Team &team, const MapInfo &mapInfo, const Legend &legend);

    bool handleClick(sf::Vector2i pos);

private:
    static constexpr float HEADER_H = 22.f;
    static constexpr float TOP      = 70.f;

    struct Section {
        std::string  title;
        bool         expanded;
        sf::FloatRect header;
    };

    float drawHeader(sf::RenderWindow &window, Section &section,
        float x, float y, float width);

    const sf::Font &_font;
    std::array<Section, 3> _sections;
};
