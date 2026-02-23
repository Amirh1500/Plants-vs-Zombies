#pragma once
#include "Moveable.hpp"

class Zombies : public Moveable {
public:
    Zombies();
    void update() override;
    void freeze(); 

    sf::Clock eatClock;
    bool isFrozenState;
};