#pragma once

#include "Common.h"
#include "managers/TextureManager.h"

class Wall : public Sprite
{
public:
    Wall(float const x, float const y);

private:
    static Texture texture;
};
