

//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#include <SFML/Graphics.hpp>
#include<iostream>
using namespace std;
using namespace sf;

class Bomb {
public:
    Bomb(); //constructor

    void place(float x, float y);
    void update(float deltaTime);
    void draw(RenderWindow& window);
    bool hasExploded() const;
    bool isActive() const;
    const Sprite* getBlasts() const;
    int getBlastCount() const;

    void checkBlockDestruction(RectangleShape* destructibleBlocks, int& numDestructibleBlocks);

    void setExploded(bool exploded);
    void setBlastCount(int count);

private:
    void explode();

    Texture texture;
    Texture lightningTexture;
    Sprite sprite;
    Sprite blasts[12];
    float timer;
    bool exploded;
    bool active;
    int blastCount;
    float blastDuration;
};


