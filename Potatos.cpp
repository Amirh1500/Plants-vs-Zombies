#include "Potatos.hpp"

// مقداردهی اولیه متغیرهای استاتیک (بیرون از توابع)
sf::Texture Potatos::t1;
sf::Texture Potatos::t2;
sf::Texture Potatos::t3;
bool Potatos::isLoaded = false;

Potatos::Potatos() {
    health = 400; 
    price = 50;   
    num_of_frames = 1; 

    
    if (!isLoaded) {
        t1.loadFromFile("photo/potato/p1.png");
        t2.loadFromFile("photo/potato/p2.png");
        t3.loadFromFile("photo/potato/p3.png");
        isLoaded = true;
    }
    
    
    obj_Textures.push_back(t1);
    obj_Textures.push_back(t2);
    obj_Textures.push_back(t3);

    if (!obj_Textures.empty()) {
        obj_Sprite.setTexture(obj_Textures[0]);
        setSize(80, 80);
    }
}

void Potatos::update() {
    
    if (!obj_Textures.empty()) {
        if (health > 260) {
            obj_Sprite.setTexture(obj_Textures[0]); 
        } else if (health > 130) {
            obj_Sprite.setTexture(obj_Textures[1]); 
        } else {
            obj_Sprite.setTexture(obj_Textures[2]); 
        }
    }
    obj_Sprite.setPosition(X, Y);
}