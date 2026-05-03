
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#include "Bomb.h"

Bomb::Bomb() : timer(3.0f), exploded(false), active(false), blastCount(0), blastDuration(0.0f) {
    // loading texture 
    if (!texture.loadFromFile("D:/VS/SumAssign 4/b.png")) {
    }
    if (!lightningTexture.loadFromFile("D:/VS/SumAssign 4/ex.png")) {

    }
    sprite.setTexture(texture);
    sprite.setScale(0.2f, 0.25f);
}

void Bomb::setExploded(bool exploded) {
    this->exploded = exploded;
}

void Bomb::setBlastCount(int count) {
    this->blastCount = count;
}

//placing bombs 
void Bomb::place(float x, float y) {
    sprite.setPosition(x, y);
    timer = 3.0f;
    exploded = false;
    active = true;
    blastCount = 0;
    blastDuration = 0.0f;
}

// blast time and duration
void Bomb::update(float deltaTime) {
    if (active) {
        if (!exploded) {
            timer -= deltaTime;
            if (timer <= 0) {
                explode();
            }
        }
        else {
            blastDuration += deltaTime;
            if (blastDuration >= 0.1f) {
                active = false;
                blastCount = 0;
            }
        }
    }
}

// drawing the bomb sprite 
void Bomb::draw( RenderWindow& window) {
    if (active) {
        if (!exploded) {
            window.draw(sprite);
        }
        else {
            for (int i = 0; i < blastCount; ++i) {
                window.draw(blasts[i]);
            }
        }
    }
}

bool Bomb::hasExploded() const {
    return exploded;
}

bool Bomb::isActive() const {
    return active;
}

const  Sprite* Bomb::getBlasts() const {
    return blasts;
}

int Bomb::getBlastCount() const {
    return blastCount;
}

// the effect of the bomb blast upto three indexes 
void Bomb::explode() {
    exploded = true;
     Vector2f pos = sprite.getPosition();
    blastCount = 12;

    for (int i = 0; i < 3; ++i) {
        blasts[i].setTexture(lightningTexture);
        blasts[i].setScale(0.25f, 0.25f); 
        blasts[i].setPosition(pos.x + (i + 1) * 40, pos.y);

        blasts[i + 3].setTexture(lightningTexture);
        blasts[i + 3].setScale(0.25f, 0.25f); 
        blasts[i + 3].setPosition(pos.x - (i + 1) * 40, pos.y);

        blasts[i + 6].setTexture(lightningTexture);
        blasts[i + 6].setScale(0.25f, 0.25f);
        blasts[i + 6].setPosition(pos.x, pos.y + (i + 1) * 40);

        blasts[i + 9].setTexture(lightningTexture);
        blasts[i + 9].setScale(0.25f, 0.25f);
        blasts[i + 9].setPosition(pos.x, pos.y - (i + 1) * 40);
    }
}

// destruction of the destrucible bombs
void Bomb::checkBlockDestruction( RectangleShape* destructibleBlocks, int& numDestructibleBlocks) {
    for (int i = 0; i < numDestructibleBlocks; ++i) {
        for (int j = 0; j < blastCount; ++j) {
            if (blasts[j].getGlobalBounds().intersects(destructibleBlocks[i].getGlobalBounds())) {
                // Remove the block by moving the last block in the array to this position
                destructibleBlocks[i] = destructibleBlocks[numDestructibleBlocks - 1];
                numDestructibleBlocks--;
                i--;
                break;
            }
        }
    }
}
