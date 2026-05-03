
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#include "Entity.h"

// destructor 
Entity::~Entity() {

}

// set position and size
Entity::Entity(float x, float y, float speed) : speed(speed), active(true) {
    sprite.setPosition(x, y);
    sprite.setScale(0.05f, 0.05f);
}

// getting position 
 Vector2f Entity::getPosition() const {
    return sprite.getPosition();
}

 // getting  bounds
 FloatRect Entity::getBounds() const {
    return sprite.getGlobalBounds();
}

 // setting entity state
void Entity::setActive(bool active) {
    this->active = active;
}

// entity state
bool Entity::isActive() const {
    return active;
}

// function to check collision 
bool Entity::checkCollision(const  RectangleShape& block, Vector2f movement) {
    FloatRect entityBounds = sprite.getGlobalBounds();
    entityBounds.left += movement.x;
    entityBounds.top += movement.y;
    return entityBounds.intersects(block.getGlobalBounds());
}

// function to check collision wih blocks 
bool Entity::checkCollisionWithBlocks(const RectangleShape* blocks, int numBlocks, Vector2f movement) {
    for (int i = 0; i < numBlocks; ++i) {
        if (checkCollision(blocks[i], movement)) {
            return true;
        }
    }
    return false;
}

// drawing the sprite
void Entity::draw( RenderWindow& window) {
    if (active) {
        window.draw(sprite);
    }
}
