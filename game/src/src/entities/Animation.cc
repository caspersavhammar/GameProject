#include "entities/Animation.h"

Animation::Animation(Texture texture, Vector2i imageCount, int imagesPerColumn, float switchTime) :

    imageCount{imageCount}, columnDivider{imageCount.x / imagesPerColumn}, switchTime{switchTime}
{
    // columnDivider = imageCount.x / imagesPerColumn;
    imgIndex.width = texture.getSize().x / static_cast<float>(imageCount.x);
    imgIndex.height = texture.getSize().y / static_cast<float>(imageCount.y);
}

void Animation::update(int row, int column, float delta)
{
    currentImage.y = row;
    totalTime += delta;

    if (totalTime >= switchTime)
    {
        totalTime -= switchTime;
        ++currentImage.x;

        if (currentImage.x >= (imageCount.x / columnDivider))
            currentImage.x = 0;
    }

    imgIndex.left = (currentImage.x + (imageCount.x / columnDivider * column)) * imgIndex.width;
    imgIndex.top = currentImage.y * imgIndex.height;
}