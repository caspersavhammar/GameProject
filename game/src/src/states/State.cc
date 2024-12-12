#include "states/State.h"

State::State(RenderWindow* window, States state) : window{window}, state{state} {}
State::~State() = default;

void State::handleResize()
{
    Vector2f size{window->getSize()};
    float windowRatio{static_cast<float>(size.x) / size.y};
    View view = window->getView();

    // Offsets + Scaling
    float x, y, width, height;

    // Window is wider than target aspect ratio
    if (windowRatio > RATIO)
    {
        x = (1 - RATIO / windowRatio) / 2.0;
        y = 0.0;
        width = RATIO / windowRatio;
        height = 1.0;
    }

    // Window is taller than target aspect ratio
    else
    {
        x = 0.0;
        y = (1 - windowRatio / RATIO) / 2.0;
        width = 1.0;
        height = windowRatio / RATIO;
    }

    view.setViewport(FloatRect(x, y, width, height));
    view.setCenter(WIDTH / 2, HEIGHT / 2);
    window->setView(view);
}
