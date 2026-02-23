#pragma once
#include "Object.hpp"
#include <iostream>

class Card : public Object {
public:
    Card(int type, float x, float y);
    
    void update() override; 
    
    void select();   
    void deselect(); 
    
    bool isSelected;
    int plantType;   

private:
    sf::Texture mLightTexture;
    sf::Texture mDarkTexture;
};