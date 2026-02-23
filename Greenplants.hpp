#pragma once
#include "Static.hpp"

class Greenplants : public Static {
public:
    Greenplants();
    void update() override;
    
    sf::Clock shootClock; 
};