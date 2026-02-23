#include "Card.hpp"
#include <string>

Card::Card(int type, float x, float y) {
    plantType = type;
    isSelected = false;
    X = x;
    Y = y;
    num_of_frames = 1; 

    std::string lightFile, darkFile;

    if (type == 1) {
        lightFile = "photo/card_pea_light.png";
        darkFile  = "photo/card_pea_dark.png";
    }
    else if (type == 2) {
        lightFile = "photo/card_wall_light.png";
        darkFile  = "photo/card_wall_dark.png";
    }
    else if (type == 3) {
        lightFile = "photo/card_sun_light.png";
        darkFile  = "photo/card_sun_dark.png";
    }
    else if (type == 4) {
        lightFile = "photo/card_snow_light.png";
        darkFile  = "photo/card_snow_dark.png";
    }

  
    if (!mLightTexture.loadFromFile(lightFile)) {
  
        std::cerr << "Error loading: " << lightFile << std::endl;
    }
    if (!mDarkTexture.loadFromFile(darkFile)) {
         std::cerr << "Error loading: " << darkFile << std::endl;
    }

  
    obj_Sprite.setTexture(mLightTexture);
    obj_Sprite.setPosition(X, Y);
    
  
    if(mLightTexture.getSize().x > 0) {
        float targetW = 60.0f;
        float targetH = 85.0f;
        obj_Sprite.setScale(targetW / mLightTexture.getSize().x, targetH / mLightTexture.getSize().y);
    }
}

! ***
void Card::update() {.
}

void Card::select() {
    isSelected = true;
    obj_Sprite.setTexture(mDarkTexture); 
}

void Card::deselect() {
    isSelected = false;
    obj_Sprite.setTexture(mLightTexture); 
}