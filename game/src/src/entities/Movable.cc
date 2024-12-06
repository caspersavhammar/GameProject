#include "entities/Movable.h"

void Movable::tick(float delta) {}

void Movable::move(Vector2f newPos, float delta)
{
    // position += (newPos * speed * delta);
}

bool Movable::canMove(Vector2f newPos)
{
    return true;
}
