#include "entities/Sprite.h"

Sprite::Sprite(Vector2f pos, string path) : position{pos}, path(path)
{
    if (!texture.loadFromFile(path))
    {
        throw OpenFileException();
    }
};
