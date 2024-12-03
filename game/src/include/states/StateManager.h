#pragma once
#include "State.h"
#include <Common.h>

class StateManager
{
public:
    int run();

private:
    std::stack<State> states{};
};
