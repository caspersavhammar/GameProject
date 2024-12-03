#include "../../include/entities/Sprite.h"

Sprite::Sprite(Vector2<float> pos, string path) : position{pos}, path(path)
{
    if (!texture.loadFromFile(path))
    {
        throw OpenFileException();
    }
};
