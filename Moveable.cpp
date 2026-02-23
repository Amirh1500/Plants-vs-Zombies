#include "Moveable.hpp"

Moveable::Moveable() {
    Speed = 0;
    health = 10;
    isMoving = true;
}

void Moveable::MoveX() {
    if (isMoving) X += Speed;
}

void Moveable::MoveY() {
    if (isMoving) Y += Speed;
}