

//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#pragma once
#include "Entity.h"
#include<iostream>
using namespace std;
using namespace sf;

class Enemy : public Entity {
public:
    Enemy(float x, float y, float speed);
    void setActive(bool active);
    void update(float deltaTime, const RenderWindow& window, RectangleShape* blocks, int numBlocks, RectangleShape* destructibleBlocks, int numDestructibleBlocks) override;

    void setPosition(const Vector2f& position);

private:
    Vector2f direction;
    float changeDirectionTime;
    float changeDirectionInterval;

    void changeDirection();
};
