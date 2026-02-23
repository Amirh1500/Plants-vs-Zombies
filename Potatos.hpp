#pragma once
#include "Static.hpp"

class Potatos : public Static {
public:
    Potatos();
    void update() override;

private:
    
    static sf::Texture t1;
    static sf::Texture t2;
    static sf::Texture t3;
    static bool isLoaded; 
};