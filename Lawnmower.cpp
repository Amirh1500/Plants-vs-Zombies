#include "Lawnmower.hpp"

Lawnmower::Lawnmower(float startX, float startY, sf::Texture& texture) : X(startX), Y(startY), isMoving(false) {
    obj_Sprite.setTexture(texture);
    obj_Sprite.setPosition(X, Y);
}

void Lawnmower::update() {
    if (isMoving) {
        X += 8.0f;
        obj_Sprite.setPosition(X, Y);
    }
}

sf::FloatRect Lawnmower::getBounds() {
    return obj_Sprite.getGlobalBounds();
}