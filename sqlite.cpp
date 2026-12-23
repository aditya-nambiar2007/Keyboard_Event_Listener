#include <stdio.h>
#include <string>
#include <iomanip>
#include <iostream>
#include <windows.h>
#include "./keys.hpp"
#include "./sqlite.hpp"

bool isValidShortcut(const std::string &shortcut)
{
    const std::string prefixes[] = {
        "CTRL+SHIFT+ALT+",
        "CTRL+SHIFT+",
        "CTRL+ALT+",
        "ALT+SHIFT+"};

    for (const std::string &prefix : prefixes)
    {
        if (shortcut.compare(0, prefix.size(), prefix) == 0)
        {
            const std::string keyName = shortcut.substr(prefix.size());
            for (const auto &key : keys)
            {
                if (key.second == keyName)
                    return true;
            }
        }
    }

    return false;
}

int main(int argc, char *argv[])
{
    init();
    if (argc > 1)
    {
        const std::string action = argv[1];
        if (action == "help")
        {
            std::cout << "Usage: sqlite insert <KEY> <PROGRAM> <PROGRAM_NAME>\n";
            std::cout << "Accepted starting formats are:\n"
                      << "  CTRL+SHIFT+ALT+<KEY>\n"
                      << "  CTRL+SHIFT+<KEY>\n"
                      << "  CTRL+ALT+<KEY>\n"
                      << "  ALT+SHIFT+<KEY>\n\n"
                      << "Please take care of spaces and the order of keys\n";
        }
        if (action == "delete" && argc >= 3)
        {
            del(argv[2]);
        }
        else if (action == "insert")
        {
            if (argc < 5)
            {
                std::cout << "Usage: sqlite insert <KEY> <PROGRAM> <PROGRAM_NAME>\n";
            }
            else if (!isValidShortcut(argv[2]))
            {
                std::cout << "Invalid key. Accepted starting formats are:\n"
                          << "  CTRL+SHIFT+ALT+<KEY>\n"
                          << "  CTRL+SHIFT+<KEY>\n"
                          << "  CTRL+ALT+<KEY>\n"
                          << "  ALT+SHIFT+<KEY>\n\n"
                          << "Please take care of spaces and the order of keys\n";
            }
            else
            {
                insert({argv[2], argv[3], argv[4]});
            }
        }
    }
    std::vector<Shortcut> shortcuts = get();

    const auto printBorder = []()
    {
        std::cout << '+' << std::string(22, '-')
                  << '+' << std::string(42, '-')
                  << '+' << std::string(92, '-') << "+\n";
    };

    printBorder();
    std::cout << "| " << std::left << std::setw(20) << "SHORTCUT"
              << " | " << std::setw(40) << "PROGRAM NAME"
              << " | " << std::setw(90) << "PROGRAM" << " |\n";
    printBorder();

    for (const Shortcut &shortcut : shortcuts)
    {
        std::cout << "| " << std::left << std::setw(20) << shortcut.shortcut
                  << " | " << std::setw(40) << shortcut.programName
                  << " | " << std::setw(90) << shortcut.exe_path_or_command
                  << " |\n";
    }
    printBorder();

    return 0;
}
