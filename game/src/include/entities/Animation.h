#pragma once

#include "Common.h"

class Animation
{
public:
    Animation(Texture texture, Vector2i imageCount, int imagesPerColumn, float switchTime);

    void update(int column, int row, float delta);

    IntRect imgIndex;

private:
    Vector2i imageCount;
    Vector2i currentImage{0, 0};
    int columnDivider;

    float totalTime{0.0f};
    float switchTime;
};
