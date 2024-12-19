#pragma once

#include "Common.h"

/** @file Animation.h
 *  @brief Slicing images i small parts to make animations.
 */

/** @brief Animation class. */
class Animation
{
public:
    /** @brief Constructor.
     *  @param texture Texture to be used for sprite.
     *  @param imageCount how many images per column and row.
     *  @param imagesPerColumn how many images the animation is.
     *  @param switchTime how fast to switch between images.
     */
    Animation(Texture texture, Vector2i imageCount, int imagesPerColumn, float switchTime);

    /** @brief Runs every tick to update the animation.
     *  @param column int What column to start the animation at.
     *  @param row int What row to start the animation at.
     *  @param delta Time since last update in seconds.
     */
    void update(int imageX, int row, float delta, bool newDirection = false);

    IntRect imgIndex;

private:
    Vector2i imageCount;
    Vector2i currentImage{0, 0};
    int imagesPerColumn;

    float totalTime{0.0f};
    float switchTime;
};
