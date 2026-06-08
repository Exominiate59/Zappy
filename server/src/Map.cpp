/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Map.cpp
*/

#include "../include/Map.hpp"

Map::Map(int width, int height) : _width(width), _height(height)
{
    _tiles.resize(height, std::vector<Tile>(width));
    spawnRessources();
}

void Map::placeResource(int amount, int Tile::*resource)
{
    for (int i = 0; i < amount; i++) {
        int x = rand() % _width;
        int y = rand() % _height;
        _tiles[y][x].*resource += 1;
    }
}

void Map::spawnRessources()
{
    placeResource(_width * _height * 0.3,  &Tile::linemate);
    placeResource(_width * _height * 0.15, &Tile::deraumere);
    placeResource(_width * _height * 0.1,  &Tile::sibur);
    placeResource(_width * _height * 0.1,  &Tile::mendiane);
    placeResource(_width * _height * 0.08, &Tile::phiras);
    placeResource(_width * _height * 0.05, &Tile::thystame);
    placeResource(_width * _height * 0.5,  &Tile::food);
}

int Map::wrap(int val, int max)
{
    return ((val % max) + max) % max;
}

Tile &Map::getTile(int x, int y)
{
    return _tiles[wrap(y, _height)][wrap(x, _width)];
}