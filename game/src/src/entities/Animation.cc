#include "entities/Animation.h"

Animation::Animation(Texture texture, Vector2i imageCount, int imagesPerColumn, float switchTime) :

    imageCount{imageCount}, imagesPerColumn{imagesPerColumn}, switchTime{switchTime}
{
    imgIndex.width = texture.getSize().x / static_cast<float>(imageCount.x);
    imgIndex.height = texture.getSize().y / static_cast<float>(imageCount.y);
}

void Animation::update(int imageX, int row, float delta, bool newDirection)
{
    currentImage.y = row;
    totalTime += delta;

    if (newDirection)
        currentImage.x = imageX;

    if (totalTime >= switchTime)
    {
        totalTime -= switchTime;
        ++currentImage.x;

        if (currentImage.x >= (imageX + imagesPerColumn))
            currentImage.x = imageX;
    }

    imgIndex.left = currentImage.x * imgIndex.width;
    imgIndex.top = currentImage.y * imgIndex.height;
}
