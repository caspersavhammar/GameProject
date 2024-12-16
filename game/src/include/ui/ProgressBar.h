#pragma once

#include "Common.h"

class ProgressBar
{
public:
    ProgressBar() = default;
    void init(Vector2f const& pos, Vector2f const& size, Color const& color, Font const& font);
    void setText(string const& newText);
    void update(string const& prefix, int current, int max);
    void draw(RenderWindow* window) const;

    static int const height{48};

private:
    RectangleShape background;
    RectangleShape bar;
    Text text;
};
