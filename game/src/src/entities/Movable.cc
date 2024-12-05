#include "entities/Movable.h"

void Movable::move(Vector2f newPos)
{
    position += (newPos * speed);
}
