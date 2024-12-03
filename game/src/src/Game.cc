#include "Game.h"

int Game::run() const
{
    StateManager state_manager{};
    return state_manager.run();
}
