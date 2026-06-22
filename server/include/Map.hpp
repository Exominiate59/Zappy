/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Map.hpp
*/

#pragma once

#include "Tile.hpp"
#include <vector>
#include <cstdlib>

class Map {
    public:
        Map(int width, int height);
        void spawnRessources();
        void respawnResources();
        int countResource(int Tile::*resource);
        Tile &getTile(int x, int y);
        int wrap(int val, int max);
        int getWidth() const { return _width; }
        int getHeight() const { return _height; }
    
    private:
        int _width;
        int _height;
        std::vector<std::vector<Tile>> _tiles;
        void placeResource(int amount, int Tile::*resource);
};