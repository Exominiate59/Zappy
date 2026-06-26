/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Item.cpp
*/

#include "Item.hpp"
#include "Layout.hpp"
#include <optional>

const sf::Texture *getHealTexture()
{
    static std::optional<sf::Texture> tex;
    static bool loaded = false;

    if (!loaded) {
        loaded = true;
        sf::Texture t;
        if (t.loadFromFile(HEAL_PATH))
            tex = std::move(t);
    }
    return tex.has_value() ? &tex.value() : nullptr;
}

const sf::Texture *getPotionTexture () 
{
    static std::optional<sf::Texture> tex;
    static bool loaded = false;

    if (!loaded) {
        loaded = true;
        sf::Texture t;
        if (t.loadFromFile(POTION_PATH))
            tex = std::move(t);
    }
    return tex.has_value() ? &tex.value() : nullptr;
}


const sf::Texture *getSwordTexture () 
{
    static std::optional<sf::Texture> tex;
    static bool loaded = false;

    if (!loaded) {
        loaded = true;
        sf::Texture t;
        if (t.loadFromFile(SWORD_PATH))
            tex = std::move(t);
    }
    return tex.has_value() ? &tex.value() : nullptr;
}

const sf::Texture *getPickaxeTexture()
{
    static std::optional<sf::Texture> tex;
    static bool loaded = false;

    if (!loaded) {
        loaded = true;
        sf::Texture t;
        if (t.loadFromFile(PICKAXE_PATH))
            tex = std::move(t);
    }
    return tex.has_value() ? &tex.value() : nullptr;
}

const sf::Texture *getPickaxeVampireTexture()
{
    static std::optional<sf::Texture> tex;
    static bool loaded = false;

    if (!loaded) {
        loaded = true;
        sf::Texture t;
        if (t.loadFromFile(PICKAXE_VAMPIRE_PATH))
            tex = std::move(t);
    }
    return tex.has_value() ? &tex.value() : nullptr;
}
const sf::Texture *getBotrkTexture()
{
    static std::optional<sf::Texture> tex;
    static bool loaded = false;

    if (!loaded) {
        loaded = true;
        sf::Texture t;
        if (t.loadFromFile(BOTRK_PATH))
            tex = std::move(t);
    }
    return tex.has_value() ? &tex.value() : nullptr;
}

const sf::Texture *getInfinitySwordTexture()
{
    static std::optional<sf::Texture> tex;
    static bool loaded = false;

    if (!loaded) {
        loaded = true;
        sf::Texture t;
        if (t.loadFromFile(INFINITY_SWORD_PATH))
            tex = std::move(t);
    }
    return tex.has_value() ? &tex.value() : nullptr;
}

const sf::Texture *getVictoryTexture()
{
    static std::optional<sf::Texture> tex;
    static bool loaded = false;

    if (!loaded) {
        loaded = true;
        sf::Texture t;
        if (t.loadFromFile(VICTORY_PATH))
            tex = std::move(t);
    }
    return tex.has_value() ? &tex.value() : nullptr;
}

const sf::Texture *getEggTexture()
{
    static std::optional<sf::Texture> tex;
    static bool loaded = false;

    if (!loaded) {
        loaded = true;
        sf::Texture t;
        if (t.loadFromFile(EGG_PATH))
            tex = std::move(t);
    }
    return tex.has_value() ? &tex.value() : nullptr;
}
