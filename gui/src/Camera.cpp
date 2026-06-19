/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Camera.cpp
*/

#include "Camera.hpp"
#include "Layout.hpp"
#include <array>
#include <string>

Camera::Camera(sf::RenderWindow &window)
{
    _view   = window.getDefaultView();
    _uiView = window.getDefaultView();
}

void Camera::handleInput(float dt)
{
    sf::Vector2f move(0.f, 0.f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z)) move.y -= SPEED * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) move.y += SPEED * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)) move.x -= SPEED * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) move.x += SPEED * dt;

    _view.move(move);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
        _view.zoom(1.f - ZOOM_SPD * dt);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
        _view.zoom(1.f + ZOOM_SPD * dt);
}

void Camera::applyTo(sf::RenderWindow &window) const
{
    window.setView(_view);
}

void Camera::resetTo(sf::RenderWindow &window) const
{
    window.setView(_uiView);
}

sf::Vector2f Camera::mapPixelToWorld(sf::RenderWindow &window, sf::Vector2i pixel) const
{
    return window.mapPixelToCoords(pixel, _view);
}

void Camera::drawControls(sf::RenderWindow &window, const sf::Font &font) const
{
    static const std::array<std::string, 5> lines = {
        "Controles :",
        "Z/S/Q/D  ->  deplacer",
        "Haut     ->  zoom +",
        "Bas      ->  zoom -",
    };

    const float lineH  = 18.f;
    const float padH   = static_cast<float>(lines.size()) * lineH + 12.f;
    const float winW   = static_cast<float>(window.getSize().x);
    const float winH   = static_cast<float>(window.getSize().y);
    const float startX = winW - SIDE_PANEL_W + 8.f;
    const float startY = winH - padH - 8.f;

    for (std::size_t i = 0; i < lines.size(); i++) {
        sf::Text text(font, lines[i], 12);
        text.setFillColor(sf::Color::White);
        text.setPosition(sf::Vector2f(startX, startY + i * lineH));
        window.draw(text);
    }
}
