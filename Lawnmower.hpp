#pragma once
#include <SFML/Graphics.hpp>

class Lawnmower {
public:
    Lawnmower(float startX, float startY, sf::Texture& texture);
    void update();
    sf::FloatRect getBounds();

    float X, Y;
    sf::Sprite obj_Sprite;
    bool isMoving;
};