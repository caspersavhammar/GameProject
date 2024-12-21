#include "Game.h"

/** @mainpage TDP005 Game Documentation
 * @section intro Introduction
 * A 2D action game built with SFML where players fight enemies, level up, and upgrade their abilities.
 *
 * @section features Key Features
 * - Player movement and combat system
 * - Enemy logic and spawning mechanics
 * - Experience and leveling system
 * - Multiple game states
 * - Upgrade system
 *
 * @section usage Building and Running
 * See README.md for build instructions and controls
 */

/** @file main.cc
 *  @brief Main entry point for the game. Creates a new Game object.
 */

/**
 *  @brief The entry point of the application.
 *  @return Status code indicating program execution result.
 *  @details Initializes and runs the game with specified display mode.
 */
int main(int argc, const char** argv)
{
    DisplayMode mode{DisplayMode::Max};

    if (argc > 1)
    {
        // Spara alla terminalargument i en lämplig behållare (vector)
        vector<string> args{argv + 1, argv + argc};

        // Iterera genom listan med kommandoradsargument och gör följande:
        for_each(args.begin(), args.end(), [&](const string& arg)
        {
            // Avgör vilken operation flag motsvarar och utför den.
            if (arg == "--fullscreen" || arg == "-F")
                mode = DisplayMode::Full;
            else if (arg == "--max" || arg == "-M")
                mode = DisplayMode::Max;
            else if (arg == "--small" || arg == "-S")
                mode = DisplayMode::Small;
            else if (arg == "--noenemies")
                NO_ENEMIES = true;
            else if (arg == "--noupgrades")
                NO_UPGRADES = true;
            else if (arg == "--noui")
                NO_UI = true;
            else if (arg == "--nodamage")
                NO_DAMAGE = true;
            else if (arg == "--showcolliders")
                SHOW_COLLIDERS = true;
            else if (arg == "--debug")
            {
                NO_ENEMIES = true;
                NO_UPGRADES = true;
                NO_UI = true;
                NO_DAMAGE = true;
                SHOW_COLLIDERS = true;
            }
            else if (arg == "--help")
            {
                cout << "Usage: " << argv[0] << " [options]\n"
                     << "   --help             Display this message.\n"
                     << "   --fullscreen       Display in fullscreen mode.\n"
                     << "   --max              Display in maximized mode.\n"
                     << "   --small            Display in small window.\n"
                     << "   --noenemies        Disable enemies.\n"
                     << "   --noupgrades       Disable upgrades.\n"
                     << "   --noui             Disable ui.\n"
                     << "   --nodamage         Disable player damage.\n"
                     << "   --showcolliders    Show colliders/hitboxes.\n"
                     << "   --debug            Disable everything + show colliders.\n";
                exit(0);
            }
            else
            {
                cout << "Unknown argument: " << arg << ".\n"
                     << "See " << argv[0] << " --help for list of arguments." << endl;
                exit(1);
            }
        });
    }

    Game game{};
    return game.run(mode);
}
