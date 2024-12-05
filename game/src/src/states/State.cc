#include "states/State.h"

State::State(RenderWindow* window, States state) : window{window}, state{state} {}
State::~State() = default;
