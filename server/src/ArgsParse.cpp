/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** ArgsParse.cpp
*/

#include "../include/ArgsParse.hpp"
#include <algorithm>

static void printHelp()
{
    std::cout << "USAGE: ./zappy_server -p port -x width -y height -n name1 name2 ... -c clientsNb -f freq\n"
              << "\tport\t\tis the port number\n"
              << "\twidth\t\tis the width of the world\n"
              << "\theight\t\tis the height of the world\n"
              << "\tnameX\t\tis the name of the team X\n"
              << "\tclientsNb\tis the number of authorized clients per team\n"
              << "\tfreq\t\tis the reciprocal of time unit for execution of actions\n";
}

Config parseArgs(int argc, char **argv)
{
    Config config;
    try {
        for (int i = 1; i < argc; i++) {
            std::string arg = argv[i];
            if (arg == "-help" || arg == "-h") {
                printHelp();
                config.port = 0;
                return config;
            } else if (arg == "-p") {
                if (i + 1 >= argc) throw std::invalid_argument("Expected value for " + arg);
                int val = std::stoi(argv[++i]);
                if (val < 0) throw std::invalid_argument("Port cannot be negative");
                config.port = static_cast<unsigned short>(val);
            } else if (arg == "-x") {
                if (i + 1 >= argc) throw std::invalid_argument("Expected value for " + arg);
                int val = std::stoi(argv[++i]);
                if (val < 0) throw std::invalid_argument("Width cannot be negative");
                config.width = static_cast<unsigned int>(val);
            } else if (arg == "-y") {
                if (i + 1 >= argc) throw std::invalid_argument("Expected value for " + arg);
                int val = std::stoi(argv[++i]);
                if (val < 0) throw std::invalid_argument("Height cannot be negative");
                config.height = static_cast<unsigned int>(val);
            } else if (arg == "-n") {
                while (i + 1 < argc && argv[i + 1][0] != '-') {
                    std::string tName = argv[++i];
                    if (tName.empty()) throw std::invalid_argument("Team name cannot be empty");
                    if (std::find(config.teamNames.begin(), config.teamNames.end(), tName) != config.teamNames.end()) {
                        throw std::invalid_argument("Duplicate team name: " + tName);
                    }
                    config.teamNames.push_back(tName);
                }
                if (config.teamNames.empty()) throw std::invalid_argument("Expected at least one team name for " + arg);
            } else if (arg == "-c") {
                if (i + 1 >= argc) throw std::invalid_argument("Expected value for " + arg);
                int val = std::stoi(argv[++i]);
                if (val < 0) throw std::invalid_argument("Clients number cannot be negative");
                config.clientsNb = static_cast<unsigned int>(val);
            } else if (arg == "-f") {
                if (i + 1 >= argc) throw std::invalid_argument("Expected value for " + arg);
                int val = std::stoi(argv[++i]);
                if (val <= 0) throw std::invalid_argument("Frequency must be strictly positive");
                config.freq = static_cast<unsigned int>(val);
            } else {
                throw std::invalid_argument("Unknown argument: " + arg);
            }
        }
        if (config.port == 0 && argc > 1) {
             throw std::invalid_argument("Missing arguments");
        }
    } catch (const std::exception &e) {
        std::cerr << "Error parsing arguments: " << e.what() << "\n";
        printHelp();
        config.port = 0; // Signals parse failure
    }
    return config;
}

int VerifConfig(const Config &config)
{
    if (config.port == 0) // Help called or parse failed
        return -1;
    if (config.port < 1024) {
        std::cerr << "Error: Port must be at least 1024 (and up to 65535)\n";
        return -1;
    }
    if (config.width < 10 || config.width > 300 || config.height < 10 || config.height > 300) {
        std::cerr << "Error: Invalid width or height (must be between 10 and 300)\n";
        return -1;
    }
    if (config.teamNames.empty()) {
        std::cerr << "Error: At least one team name must be provided\n";
        return -1;
    }
    if (config.clientsNb < 1) {
        std::cerr << "Error: Invalid clients number (must be >= 1)\n";
        return -1;
    }
    if (config.freq < 2 || config.freq > 10000) {
        std::cerr << "Error: Invalid frequency (suggested between 2 and 10000)\n";
        return -1;
    }
    return 0;
}