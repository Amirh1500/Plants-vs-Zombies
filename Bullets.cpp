#include "Bullets.hpp"

Bullets::Bullets(bool frozen) {
    Speed = 5.0f;
    health = 1;
    isFrozen = frozen;
    num_of_frames = 1;

    sf::Texture t;
    if (isFrozen) {
        t.loadFromFile("photo/bullet_frozen.png");
    } else {
        t.loadFromFile("photo/bullet.png");
    }
    obj_Textures.push_back(t);

    if (!obj_Textures.empty()) {
        obj_Sprite.setTexture(obj_Textures[0]);
        setSize(25, 25);
    }
}

void Bullets::update() {
    MoveX();
    obj_Sprite.setPosition(X, Y);
}