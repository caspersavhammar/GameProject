#pragma once

#include "Common.h"

class Grass : public Sprite
{
public:
    Grass(float const x, float const y);

private:
    static Texture texture;
};
