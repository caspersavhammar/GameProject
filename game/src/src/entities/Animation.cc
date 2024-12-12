#include "entities/Animation.h"

Animation::Animation(Texture texture, Vector2i imageCount, float switchTime) :

    imageCount{imageCount}, switchTime{switchTime}, currentImage{0, 0}
{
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

        if (currentImage.x >= (imageCount.x / 4))
            currentImage.x = 0;
    }

    imgIndex.left = (currentImage.x + (imageCount.x / 4 * column)) * imgIndex.width;
    imgIndex.top = currentImage.y * imgIndex.height;
}