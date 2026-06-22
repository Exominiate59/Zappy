/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** CommandValidator.cpp
*/

#include "CommandValidator.hpp"
#include <sstream>
#include <vector>
#include <cctype>
#include <iostream>

bool CommandValidator::isUint(const std::string &s)
{
    if (s.empty())
        return false;
    for (char c : s)
        if (!std::isdigit(static_cast<unsigned char>(c)))
            return false;
    return true;
}

bool CommandValidator::isId(const std::string &s)
{
    return s.size() >= 2 && s[0] == '#' && isUint(s.substr(1));
}

bool CommandValidator::isValid(const std::string &line) const
{
    std::istringstream ss(line);
    std::vector<std::string> tok;
    std::string t;

    while (ss >> t)
        tok.push_back(t);
    if (tok.empty())
        return false;

    const std::string &cmd = tok[0];
    const std::size_t args = tok.size() - 1;

    if (cmd == "msz" || cmd == "mct" || cmd == "tna" || cmd == "sgt")
        return args == 0;
    if (cmd == "sst")
        return args == 1 && isUint(tok[1]);
    if (cmd == "bct")
        return args == 2 && isUint(tok[1]) && isUint(tok[2]);
    if (cmd == "ppo" || cmd == "plv" || cmd == "pin")
        return args == 1 && isId(tok[1]);

    std::cerr << "[GUI] unknown command: '" << cmd << "'\n"
              << "      valid commands: msz, mct, tna, sgt, "
              << "sst T, bct X Y, ppo #n, plv #n, pin #n\n";
    return false;
}
