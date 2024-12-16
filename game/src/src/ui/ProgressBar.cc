#include "ui/ProgressBar.h"

void ProgressBar::init(Vector2f const& pos, Vector2f const& size, Color const& color, Font const& font)
{
    background.setSize(size);
    background.setPosition(pos);
    background.setFillColor(Color(color.r, color.g, color.b, 100));

    bar.setSize(size);
    bar.setPosition(pos);
    bar.setFillColor(color);

    text.setFont(font);
    text.setCharacterSize(size.y);
}

void ProgressBar::setText(string const& newText)
{
    text.setString(newText);

    FloatRect bounds = text.getLocalBounds();
    Vector2f pos = background.getPosition();
    Vector2f size = background.getSize();

    text.setOrigin(bounds.width / 2, bounds.height / 2);
    text.setPosition(pos.x + (size.x / 2), pos.y + (size.y / 2) - bounds.top);
}

void ProgressBar::update(string const& prefix, int current, int max)
{
    float percentage{std::clamp(static_cast<float>(current) / max, 0.f, 100.f)};
    Vector2f size = background.getSize();
    bar.setSize(Vector2f{size.x * percentage, size.y});

    string newText{prefix + " " + std::to_string(current) + "/" + std::to_string(max)};
    setText(newText);
}

void ProgressBar::draw(RenderWindow* window) const
{
    window->draw(background);
    window->draw(bar);
    window->draw(text);
}
