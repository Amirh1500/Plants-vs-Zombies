#include "Greenplants.hpp"
#include <string>

Greenplants::Greenplants() {
    health = 100;
    price = 100;
    
    
    num_of_frames = 59; 

    for (int i = 0; i <= num_of_frames; i++) {
        sf::Texture t;
    
        if (t.loadFromFile("photo/peashooters/tile0" + std::to_string(i) + ".png")) {
            obj_Textures.push_back(t);
        }
    }

    if (!obj_Textures.empty()) {
        obj_Sprite.setTexture(obj_Textures[0]);
        setSize(80, 80);
    }
}

void Greenplants::update() {
    next_frame();
    obj_Sprite.setPosition(X, Y);
}