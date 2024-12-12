#include "Common.h"

class Animation
{
public:
    Animation(Texture texture, Vector2i imageCount, float switchTime);

    void update(int row, int column, float deltaTime);

    IntRect imgIndex;

private:
    Vector2i imageCount;
    Vector2i currentImage;

    float totalTime{0.0f};
    float switchTime{0.0f};
};
