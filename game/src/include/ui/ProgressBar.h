#pragma once

#include "Common.h"

/** @file ProgressBar.h
 *  @brief Progress bar for displaying HP, XP and such.
 */

/** @brief UI component for displaying a progress bar. */
class ProgressBar
{
public:
    /** @brief Default constructor. */
    ProgressBar() = default;

    /** @brief Initialize progress bar properties.
     *  @param pos Position of the bar.
     *  @param size Dimensions of the bar.
     *  @param color Bar fill color.
     *  @param font Text font.
     */
    void init(Vector2f const& pos, Vector2f const& size, Color const& color, Font const& font);

    /** @brief Set display text.
     *  @param newText Text to display.
     */
    void setText(string const& newText);

    /** @brief Update progress bar state.
     *  @param prefix Text prefix.
     *  @param current Current value.
     *  @param max Maximum value.
     */
    void update(string const& prefix, int current, int max);

    /** @brief Draw progress bar to window.
     *  @param window Window to draw on.
     */
    void draw(RenderWindow* window) const;

    static int const height{48};

private:
    RectangleShape background;
    RectangleShape bar;
    Text text;
};
