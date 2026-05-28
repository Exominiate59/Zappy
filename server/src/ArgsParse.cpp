/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** ArgsParse.cpp
*/

#include "../include/ArgsParse.hpp"

Config parseArgs(int argc, char **argv)
{
    Config config;
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "-p") {
            config.port = static_cast<unsigned short>(std::stoi(argv[++i]));
        } else if (std::string(argv[i]) == "-x") {
            config.width = static_cast<unsigned int>(std::stoi(argv[++i]));
        } else if (std::string(argv[i]) == "-y") {
            config.height = static_cast<unsigned int>(std::stoi(argv[++i]));
        } else if (std::string(argv[i]) == "-n") {
            while (++i < argc && argv[i][0] != '-') {
                config.teamNames.push_back(argv[i]);
            }
            i--;
        } else if (std::string(argv[i]) == "-c") {
            config.clientsNb = static_cast<unsigned int>(std::stoi(argv[++i]));
        } else if (std::string(argv[i]) == "-f") {
            config.freq = static_cast<unsigned int>(std::stoi(argv[++i]));
        }
    }
    return config;
}

int VerifConfig(const Config &config)
{
    if (config.port < 1024 || config.port > 49151) {
        std::cout << "Value must be between 1024 and 65535\n";
        return -1;
    }
    if (config.width < 10 || config.width > 1000
        || config.height < 10 || config.height > 1000) {
        std::cout << "Error: Invalid width/height\n";
        return -1;
    }
    if (config.teamNames.size() > 4) {
        std::cout << "Error: Invalid team names\n";
        return -1;
    }
    if (config.clientsNb < 1 || config.freq < 1) {
        std::cout << "Error: Invalid clients number or frequency\n";
        return -1;
    }
    return 0;
}