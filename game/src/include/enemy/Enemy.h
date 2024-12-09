#pragma once
#include "Common.h"
#include "entities/Entity.h"

class Enemy : public Entity
{
public:
    // Constructor
    Enemy() = default;
    virtual ~Enemy() = default;
};