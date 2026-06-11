/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Args.hpp
*/

#pragma once

#include <string>
#include <optional>

struct Args {
    std::string host = "localhost";
    unsigned short port = 0;
};

std::optional<Args> parseArgs(int argc, char **argv);
