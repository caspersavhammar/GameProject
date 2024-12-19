#pragma once

#include <cmath>

inline float easeOutExpo(float t, float start, float end, float duration)
{
    if (t >= duration)
        return end;
    return start + (end - start) * (1 - std::pow(2, -10 * t / duration));
}
