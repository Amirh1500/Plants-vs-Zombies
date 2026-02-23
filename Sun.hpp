#pragma once
#include "Moveable.hpp"

class Sun : public Moveable {
public:
    Sun();
    void update() override;

    float targetY;     
    sf::Clock aliveClock; 
};