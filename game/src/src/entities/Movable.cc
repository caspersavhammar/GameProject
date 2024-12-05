#include "entities/Movable.h"

void Movable::tick(float delta) {}

// void Movable::move(Vector2f newPos)
// {
//     position += (newPos * speed);
// }

bool Movable::canMove(Vector2f newPos)
{
    return true;
}
