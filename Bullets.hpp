#pragma once
#include "Moveable.hpp"

class Bullets : public Moveable {
public:
    Bullets(bool frozen = false); 
    
    void update() override;

    bool isFrozen;
};