
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#include "Enemy.h"

// loading the texture 
Enemy::Enemy(float x, float y, float speed) : Entity(x, y, speed), changeDirectionTime(0.f), changeDirectionInterval(2.f) {
    if (!texture.loadFromFile("D:/VS/SumAssign 4/emy.png")) {
    }
    sprite.setTexture(texture);
    sprite.setScale(0.2f, 0.2f);
    changeDirection();
}

// setting the position 
void Enemy::setPosition(const Vector2f& position) {
    sprite.setPosition(position);
}

//checking the bomb state  
void Enemy::setActive(bool active) {
    this->active = active;
}

// updating the enemy 
void Enemy::update(float deltaTime, const  RenderWindow& window,  RectangleShape* blocks, int numBlocks,  RectangleShape* destructibleBlocks, int numDestructibleBlocks) {
    if (!active) {
        return;
    }

    changeDirectionTime += deltaTime;
    if (changeDirectionTime >= changeDirectionInterval) {
        changeDirection();
        changeDirectionTime = 0.f;
    }

     Vector2f movement = direction * speed * deltaTime;

     // change direction if the enemy collides with any of the boxes 
    if (checkCollisionWithBlocks(blocks, numBlocks, movement) || checkCollisionWithBlocks(destructibleBlocks, numDestructibleBlocks, movement)) {
        movement = { 0.f, 0.f };
        changeDirection();
    }

     FloatRect enemyBounds = sprite.getGlobalBounds();
     Vector2u windowSize = window.getSize();

     // change the direction if it collides woth the window boundaries 
    if (enemyBounds.left + movement.x < 0 || enemyBounds.left + enemyBounds.width + movement.x > windowSize.x ||
        enemyBounds.top + movement.y < 0 || enemyBounds.top + enemyBounds.height + movement.y > windowSize.y) {
        movement = { 0.f, 0.f };
        changeDirection();
    }
    sprite.move(movement);
}

//randomly change direction 
void Enemy::changeDirection() {
    int randomDirection = rand() % 4;
    switch (randomDirection) {
    case 0: direction = { 1.f, 0.f }; break; // Move right
    case 1: direction = { -1.f, 0.f }; break; // Move left
    case 2: direction = { 0.f, 1.f }; break; // Move down
    case 3: direction = { 0.f, -1.f }; break; // Move up
    }
}
