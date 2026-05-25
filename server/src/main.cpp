/*
** EPITECH PROJECT, 2024
** Zappy Server
** File description:
** Entry point
*/

#include "../include/ArgsParse.hpp"
#include <iostream>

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
    Config config = parseArgs(argc, argv);
    if (VerifConfig(config) == -1) {
        std::cerr << "Error: Invalid configuration\n";
        usage(argv[0]);
        return 84;
    }
    return 0;
}
