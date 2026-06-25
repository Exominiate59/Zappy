/*
** EPITECH PROJECT, 2024
** Zappy Server
** File description:
** Entry point
*/

#include "ArgsParse.hpp"
#include "Server.hpp"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

static void printBanner(const Config &config)
{
    const char *R = "\033[0m";
    const char *B = "\033[1m";
    const char *G = "\033[32m";
    const char *C = "\033[36m";
    const char *Y = "\033[33m";

    std::string teams;
    for (size_t i = 0; i < config.teamNames.size(); i++) {
        if (i) teams += ", ";
        teams += config.teamNames[i];
    }

    std::cout << "\n"
        << C << B << "  ╔══════════════════════════════════════════╗\n"
        << "  ║" << R << "               " << B << Y << "ZAPPY SERVER" << R
        << "               " << C << B << "║\n"
        << "  ╠══════════════════════════════════════════╣\n" << R;

    auto row = [&](const char *label, const std::string &val) {
        std::cout << C << B << "  ║" << R
                  << "  " << std::left << std::setw(12) << label
                  << C << B << "│" << R
                  << "  " << Y << std::left << std::setw(24) << val << R << " "
                  << C << B << "║" << R << "\n";
    };

    row("Port",      std::to_string(config.port));
    row("Map",       std::to_string(config.width) + " x " + std::to_string(config.height));
    row("Teams",     teams);
    row("Clients",   std::to_string(config.clientsNb) + " / team");
    row("Frequency", std::to_string(config.freq) + " Hz");
    row("Eggs",      std::to_string(config.clientsNb * config.teamNames.size()) + " spawned");

    std::cout << C << B << "  ╚══════════════════════════════════════════╝\n" << R
              << "\n  " << G << B << "● RUNNING" << R
              << "  —  port " << Y << B << config.port << R << "\n\n";
}

static void usage(const char *bin)
{
    std::cout << "USAGE: " << bin
              << " -p port -x width -y height"
              << " -n name1 name2 ... -c clientsNb -f freq\n";
}

int main(int argc, char **argv)
{
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "-h") {
            usage(argv[0]);
            return 0;
        }
    }
    srand(static_cast<unsigned int>(time(nullptr)));
    Config config = parseArgs(argc, argv);
    if (VerifConfig(config) == -1) {
        usage(argv[0]);
        return 84;
    }
    printBanner(config);
    Server server(config);
    server.run();
    return 0;
}
