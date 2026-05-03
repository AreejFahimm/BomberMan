
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#pragma once
#include "Entity.h"
#include<iostream>
using namespace std;

class Player : public Entity {
public:
    Player(float x, float y);
    void update(float deltaTime, const RenderWindow& window, RectangleShape* blocks, int numBlocks, RectangleShape* destructibleBlocks, int numDestructibleBlocks) override;

    void setPosition(const Vector2f& position);
};
