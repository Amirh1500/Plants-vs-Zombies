#include "Sun.hpp"
#include <cstdlib> 

Sun::Sun() {
    Speed = 2.0f; 
    
  
    int randomX = 100 + (rand() % 800);
    X = (float)randomX;
    Y = -80; 
    targetY = 200 + (rand() % 300); 


    num_of_frames = 1; 

    sf::Texture t;

    if (t.loadFromFile("photo/sun.png")) {
        obj_Textures.push_back(t);
    }

    
    if (!obj_Textures.empty()) {
        obj_Sprite.setTexture(obj_Textures[0]);
        
    
        sf::Vector2u size = obj_Textures[0].getSize();
        obj_Sprite.setOrigin(size.x / 2, size.y / 2);
        
        setSize(80, 80);
    }
}

void Sun::update() {
    
    if (Y < targetY) {
        MoveY();
    }
    
    obj_Sprite.rotate(1.5f); 
    obj_Sprite.setPosition(X, Y);
}