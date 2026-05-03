
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4


#include "Player.h"

// loading the texture 
Player::Player(float x, float y) : Entity(x, y, 200.0f) {
    if (!texture.loadFromFile("D:/VS/SumAssign 4/pla.png")) {
    }
    sprite.setTexture(texture);
    sprite.setScale(0.1f, 0.1f);
}

// setting position
void Player::setPosition(const Vector2f& position) {
    sprite.setPosition(position);
}

//update fuction 
void Player::update(float deltaTime, const  RenderWindow& window,  RectangleShape* blocks, int numBlocks,  RectangleShape* destructibleBlocks, int numDestructibleBlocks) {
     Vector2f movement(0.f, 0.f);

     // movement of the player using the keyboard keys 
    if ( Keyboard::isKeyPressed( Keyboard::W) ||  Keyboard::isKeyPressed( Keyboard::Up)) {
        movement.y -= speed * deltaTime;
    }
    else if ( Keyboard::isKeyPressed( Keyboard::S) ||  Keyboard::isKeyPressed( Keyboard::Down)) {
        movement.y += speed * deltaTime;
    }

    if ( Keyboard::isKeyPressed( Keyboard::A) ||  Keyboard::isKeyPressed( Keyboard::Left)) {
        movement.x -= speed * deltaTime;
    }
    else if ( Keyboard::isKeyPressed( Keyboard::D) ||  Keyboard::isKeyPressed( Keyboard::Right)) {
        movement.x += speed * deltaTime;
    }

    if (checkCollisionWithBlocks(blocks, numBlocks, movement) || checkCollisionWithBlocks(destructibleBlocks, numDestructibleBlocks, movement)) {
        movement = { 0.f, 0.f };
    }

     FloatRect playerBounds = sprite.getGlobalBounds();
     Vector2u windowSize = window.getSize();

     // restricting the player movement in the window 

    if (playerBounds.left + movement.x < 0) {
        movement.x = -playerBounds.left;
    }
    else if (playerBounds.left + playerBounds.width + movement.x > windowSize.x) {
        movement.x = windowSize.x - (playerBounds.left + playerBounds.width);
    }

    if (playerBounds.top + movement.y < 0) {
        movement.y = -playerBounds.top;
    }
    else if (playerBounds.top + playerBounds.height + movement.y > windowSize.y) {
        movement.y = windowSize.y - (playerBounds.top + playerBounds.height);
    }

    sprite.move(movement);
}
