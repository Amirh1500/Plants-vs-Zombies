#include "Sunflowers.hpp"
#include <string> 

Sunflowers::Sunflowers() {
    health = 50;  
    price = 50;   
    num_of_frames = 24; 

   
    for (int i = 1; i <= num_of_frames; i++) {
        sf::Texture t;
  
        if (t.loadFromFile("photo/sunflower/tile0" + std::to_string(i) + ".png")) {
            obj_Textures.push_back(t);
        }
    }

  
    if (!obj_Textures.empty()) {
        obj_Sprite.setTexture(obj_Textures[0]);
        setSize(80, 80);
    }
}

void Sunflowers::update() {
  
    next_frame();
    obj_Sprite.setPosition(X, Y);
}