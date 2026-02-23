#pragma once
#include "Object.hpp"

class Moveable : public Object {
public:
    Moveable();
    
    float Speed;
    int health;
    bool isMoving;

    void MoveX(); 
    void MoveY(); 
    
   
};