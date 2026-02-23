#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Object {
public:
    Object();
    virtual ~Object() {} 

    float X, Y;
    sf::Sprite obj_Sprite;
    
    ***
    std::vector<sf::Texture> obj_Textures; 

   
    sf::Clock movementClock;
    int num_of_frames;
    int frame_duration; 

    void setSize(float w, float h);
    sf::FloatRect getBounds();
    void next_frame();
    
    virtual void update() = 0; 
};