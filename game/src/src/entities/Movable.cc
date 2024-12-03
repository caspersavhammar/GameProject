#include "../../include/entities/Movable.h"

void Movable::move()
{
    position += (direction * speed);
}
