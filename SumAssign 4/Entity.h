

//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#pragma once
#include <SFML/Graphics.hpp>
#include<iostream>
using namespace std;
using namespace sf;

// abstract class
class Entity {
public:
    Entity(float x, float y, float speed);
    virtual ~Entity() ;
    virtual void update(float deltaTime, const  RenderWindow& window,  RectangleShape* blocks, int numBlocks,  RectangleShape* destructibleBlocks, int numDestructibleBlocks) = 0;
    virtual void draw( RenderWindow& window);
    Vector2f getPosition() const;
    FloatRect getBounds() const;
    void setActive(bool active);
    bool isActive() const;

protected:
     Texture texture;
     Sprite sprite;
     float speed;
     bool active;
     bool checkCollision(const  RectangleShape& block,  Vector2f movement);
     bool checkCollisionWithBlocks(const  RectangleShape* blocks, int numBlocks,  Vector2f movement);
};
