#pragma once
#include "Static.hpp"

class SnowPea : public Static {
public:
    SnowPea();
    void update() override;
    
    sf::Clock shootClock;
};