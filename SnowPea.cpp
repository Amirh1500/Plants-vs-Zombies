#include "SnowPea.hpp"
#include <string>

SnowPea::SnowPea() {
    health = 100; 
    price = 150; 
    
  
    num_of_frames = 59; 

    for (int i = 0; i <= num_of_frames; i++) {
        sf::Texture t;
        
        if (t.loadFromFile("photo/snowshooter/tile0" + std::to_string(i) + ".png")) {
            obj_Textures.push_back(t);
        }
    }

    if (!obj_Textures.empty()) {
        obj_Sprite.setTexture(obj_Textures[0]);
        setSize(80, 80);
        
        
        obj_Sprite.setColor(sf::Color(150, 255, 255)); 
    }
}

void SnowPea::update() {
    next_frame(); 
    obj_Sprite.setPosition(X, Y);
}