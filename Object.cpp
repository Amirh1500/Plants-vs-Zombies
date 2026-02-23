#include "Object.hpp"

Object::Object() {
    X = 0; Y = 0;
    num_of_frames = 1;
    frame_duration = 150; 
}

void Object::next_frame() {
    if (obj_Textures.empty()) return;

   
    int frame_no = (movementClock.getElapsedTime().asMilliseconds() / frame_duration) % num_of_frames;

   
    if (frame_no < obj_Textures.size()) {
        obj_Sprite.setTexture(obj_Textures[frame_no]);
    }
}

void Object::setSize(float w, float h) {
    if (obj_Textures.empty()) return;
    
   
    sf::Vector2u texSize = obj_Sprite.getTexture()->getSize();
    float scaleX = w / (float)texSize.x;
    float scaleY = h / (float)texSize.y;
    obj_Sprite.setScale(scaleX, scaleY);
}

sf::FloatRect Object::getBounds() {
    return obj_Sprite.getGlobalBounds();
}