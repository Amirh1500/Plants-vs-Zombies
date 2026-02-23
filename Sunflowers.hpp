#pragma once
#include "Static.hpp"

class Sunflowers : public Static {
public:
    Sunflowers();
    void update() override;

    sf::Clock productionClock; 
};