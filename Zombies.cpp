#include "Zombies.hpp"
#include <string> 

Zombies::Zombies() {
    health = 10;
    Speed = -0.5f; 
    isFrozenState = false;
    
    
    num_of_frames = 29; 

    
    for (int i = 0; i <= num_of_frames; i++) {
        sf::Texture t;
    
        if (t.loadFromFile("photo/zombie/tile0" + std::to_string(i) + ".png")) {
            obj_Textures.push_back(t);
        }
    }

    
    if (!obj_Textures.empty()) {
        obj_Sprite.setTexture(obj_Textures[0]);
        setSize(90, 140);
    }
    X = 1050; 
}

void Zombies::update() {
    MoveX();
    next_frame(); 
    obj_Sprite.setPosition(X, Y);
}

void Zombies::freeze() {
    if (!isFrozenState) { 
        Speed = Speed / 2; 
        obj_Sprite.setColor(sf::Color(100, 100, 255)); 
        isFrozenState = true;
    }
}