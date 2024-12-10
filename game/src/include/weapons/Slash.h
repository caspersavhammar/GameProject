#pragma once

#include "Attack.h"
#include <SFML/System/Vector2.hpp>

class Slash : public Attack
{
public:
    Slash(Vector2f startPos, Vector2f targetPos, Entity* player);
};
