
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4


#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <sstream>
#include <fstream>
#include "Player.h"
#include "Bomb.h"
#include "Enemy.h"

using namespace std;
using namespace sf;

// Game states
const int MENU = 0;
const int GAME = 1;
const int GAME_OVER = 2;
const int GAME_WIN = 3;
const int SAVE_GAME = 4;
const int LOAD_GAME = 5;

const int MAX_BOMBS = 10;
const int MAX_BLOCKS = 32;
const int MAX_DESTRUCTIBLE_BLOCKS = 32;
const int MAX_ENEMIES = 10;

// function to check player in blast
bool checkPlayerInBlast(const Player& player, const Bomb* bombs, int bombCount) {
    //getting bounds 
    FloatRect playerBounds = player.getBounds();
    for (int i = 0; i < bombCount; i++) {
        // self explanatory 
        if (bombs[i].isActive() && bombs[i].hasExploded()) {
            const Sprite* blasts = bombs[i].getBlasts();
            for (int j = 0; j < bombs[i].getBlastCount(); j++) {
                if (blasts[j].getGlobalBounds().intersects(playerBounds)) {
                    return true;
                }
            }
        }
    }
    return false;
}
// function to check enenmy in blast
bool checkEnemyInBlast(Enemy* enemies, int numEnemies, const Bomb* bombs, int bombCount) {
    for (int i = 0; i < numEnemies; i++) {
        if (!enemies[i].isActive()) {
            continue;
        }
        // getting bounds 
        FloatRect enemyBounds = enemies[i].getBounds();
        for (int j = 0; j < bombCount; j++) {
            if (bombs[j].isActive() && bombs[j].hasExploded()) {
                const Sprite* blasts = bombs[j].getBlasts();
                for (int k = 0; k < bombs[j].getBlastCount(); k++) {
                    if (blasts[k].getGlobalBounds().intersects(enemyBounds)) {
                        enemies[i].setActive(false);
                        break;
                    }
                }
            }
        }
    }
    return false;
}

// for the random position initialization for the enemies 
Vector2f getRandomPosition(int width, int height) {
    return Vector2f(rand() % width, rand() % height);
}

bool checkPlayerCollisionWithEnemies(const Player& player, const Enemy* enemies, int numEnemies) {
    FloatRect playerBounds = player.getBounds();
    for (int i = 0; i < numEnemies; ++i) {
        if (enemies[i].isActive() && enemies[i].getBounds().intersects(playerBounds)) {
            return true;
        }
    }
    return false;
}

bool checkPlayerCollisionWithExit(const Player& player, const Text& exitText) {
    return player.getBounds().intersects(exitText.getGlobalBounds());
}

void saveGameState(const Player& player, const Enemy* enemies, int numEnemies, const Bomb* bombs, int bombCount, const RectangleShape* destructibleBlocks, int numDestructibleBlocks) {
    ofstream outFile("gamestate.txt");

    // Save player position
    outFile << player.getPosition().x << " " << player.getPosition().y << endl;

    // Save enemy positions and states
    for (int i = 0; i < numEnemies; ++i) {
        outFile << enemies[i].getPosition().x << " " << enemies[i].getPosition().y << " " << enemies[i].isActive() << endl;
    }

    // Save bomb positions and states
    for (int i = 0; i < bombCount; ++i) {
        outFile << bombs[i].isActive() << " " << bombs[i].hasExploded() << " " << bombs[i].getBlastCount() << " " << bombs[i].getBlasts()->getPosition().x << " " << bombs[i].getBlasts()->getPosition().y << endl;
    }

    // Save destructible blocks positions
    for (int i = 0; i < numDestructibleBlocks; ++i) {
        outFile << destructibleBlocks[i].getPosition().x << " " << destructibleBlocks[i].getPosition().y << endl;
    }

    outFile.close();
}

void loadGameState(Player& player, Enemy* enemies, int numEnemies, Bomb* bombs, int bombCount, RectangleShape* destructibleBlocks, int& numDestructibleBlocks) {
    ifstream inFile("gamestate.txt");

    float x, y;
    bool active, exploded;
    int blastCount;

    // Load player position
    inFile >> x >> y;
    player.setPosition(Vector2f(x, y));

    // Load enemy positions and states
    for (int i = 0; i < numEnemies; ++i) {
        inFile >> x >> y >> active;
        enemies[i].setPosition(Vector2f(x, y));
        enemies[i].setActive(active);
    }

    // Load bomb positions and states
    for (int i = 0; i < bombCount; ++i) {
        inFile >> active >> exploded >> blastCount >> x >> y;
        if (active) {
            bombs[i].place(x, y);
            bombs[i].setExploded(exploded);
            bombs[i].setBlastCount(blastCount);
        }
    }

    // Load destructible blocks positions
    for (int i = 0; i < numDestructibleBlocks; ++i) {
        inFile >> x >> y;
        destructibleBlocks[i].setPosition(Vector2f(x, y));
    }

    inFile.close();
}

int main() {
    // creating window with title of bomberman
    RenderWindow window(VideoMode(800, 600), "Bomberman");

    // setting an icon
    Image icon;
    if (!icon.loadFromFile("D:/VS/SumAssign 4/icon.jpg")) {
        cout << "No icon found" << endl;
       // return -1;
    }
    window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());

   // srand(static_cast<unsigned>(time(0)));

    // Initial game state
    int gameState = MENU;

    // loading font 
    Font font;
    if (!font.loadFromFile("D:/VS/SumAssign 4/arial/arial.ttf")) {
        cout << "No font found" << endl;
        return -1;
    }
    // loading font 2 
    Font font1;
    if (!font1.loadFromFile("D:/VS/SumAssign 4/font/font.ttf")) {
        cout << "No font found" << endl;
        return -1;
    }

    Texture partyPopperTexture;
    if (!partyPopperTexture.loadFromFile("D:/VS/SumAssign 4/ppp.png")) {
        cout << "No partypopper found" << endl;
        return -1;
    }
    Sprite partyPopperSprite(partyPopperTexture);
    partyPopperSprite.setScale(0.6f, 0.6f); // adjusting the scale
    partyPopperSprite.setPosition(510, 300); // Positioning it 

    Texture skull;
    if (!skull.loadFromFile("D:/VS/SumAssign 4/skull.png")) {
        cout << "No skull found" << endl;
        return -1;
    }
    Sprite skullo(skull);
    skullo.setScale(0.4f, 0.4f); // adjusting the scale
    skullo.setPosition(550, 285); // Positioning it 

    Text bomber("BOMBER", font1, 150);
    bomber.setPosition(20, 10);
    bomber.setFillColor(Color::Red);

    Text man("MAN", font1, 150);
    man.setPosition(350, 150);
    man.setFillColor(Color::Red);

    Text startGame("Press ENTER to start", font, 30);
    startGame.setPosition(280, 380);

    Text loadGame("Press L to load game", font, 30);
    loadGame.setPosition(280, 420);

    Text by("Prepared by ", font1, 50);
    by.setPosition(70, 500);

    Text name("AREEJ FAHIM ", font1, 50);
    name.setPosition(390, 500);
    name.setFillColor(Color::Green);

    sf::Text gameOverText("GAME OVER", font1, 70);
    gameOverText.setPosition(330, 220);
    gameOverText.setFillColor(sf::Color::White);

    Text gameWinText("YOU WIN!", font1, 70);
    gameWinText.setPosition(330, 220);
    gameWinText.setFillColor(Color::White);

    Texture go;
    if (!go.loadFromFile("D:/VS/SumAssign 4/wow.jpg")) {
        return -1;
    }
    Sprite gameo(go);

    Texture menubomb;
    if (!menubomb.loadFromFile("D:/VS/SumAssign 4/bomb menu.png")) {
        return -1;
    }
    Sprite menuBombSprite(menubomb);
    menuBombSprite.setScale(0.7f, 0.7f);
    menuBombSprite.setPosition(100, 230);

    Texture gameBackgroundTexture;
    if (!gameBackgroundTexture.loadFromFile("D:/VS/SumAssign 4/gre.jpg")) {
        return -1;
    }
    Sprite gameBackgroundSprite(gameBackgroundTexture);

    // Scaling the backgrounds to fit the window size
    Vector2u windowSize = window.getSize();
    Vector2u redTextureSize = go.getSize();
    Vector2u greenTextureSize = gameBackgroundTexture.getSize();
    float redScaleX = static_cast<float>(windowSize.x) / redTextureSize.x;
    float redScaleY = static_cast<float>(windowSize.y) / redTextureSize.y;
    float greenScaleX = static_cast<float>(windowSize.x) / greenTextureSize.x;
    float greenScaleY = static_cast<float>(windowSize.y) / greenTextureSize.y;
    gameo.setScale(redScaleX, redScaleY);
    gameBackgroundSprite.setScale(greenScaleX, greenScaleY);

    // player initial spawn location
    Player player(5, 5);

    Texture blockTexture;
    if (!blockTexture.loadFromFile("D:/VS/SumAssign 4/block.jpg")) {
        return -1;
    }

    Texture destructibleBlockTexture;
    if (!destructibleBlockTexture.loadFromFile("D:/VS/SumAssign 4/dblock.jpg")) {
        return -1;
    }

    RectangleShape blocks[MAX_BLOCKS];
    RectangleShape destructibleBlocks[MAX_DESTRUCTIBLE_BLOCKS];

    int numBlocks = 32; // Initial number of indestructible blocks
    int numDestructibleBlocks = 32; // Initial number of destructible blocks

    // Placing indestructible blocks at different positions
    Vector2f blockPositions[MAX_BLOCKS] = {
        {60, 60}, {180, 415}, {60, 180}, {60, 530},
        {60, 300}, {60, 415}, {180, 530}, {660, 415},
        {540, 415}, {420, 415}, {300, 415}, {60, 415},
        {60, 530}, {300, 530}, {420, 530}, {540, 530},
        {660, 530}, {180, 60}, {180, 180}, {180, 300},
        {300, 60}, {300, 180}, {300, 300}, {420, 60},
        {420, 180}, {420, 300}, {540, 60}, {540, 180},
        {540, 300}, {660, 60}, {660, 180}, {660, 300}
    };

    for (int i = 0; i < numBlocks; ++i) {
        blocks[i].setSize(Vector2f(40.f * 0.5f, 40.f * 0.5f)); // Setting block size
        blocks[i].setTexture(&blockTexture);
        blocks[i].setPosition(blockPositions[i]);
        blocks[i].setScale(2.7f, 2.7f);
    }

    // Placing destructible blocks in gaps
    sf::Vector2f destructibleBlockPositions[MAX_DESTRUCTIBLE_BLOCKS] = {
        {120, 60}, {240, 60}, {360, 60}, {480, 60},
        {600, 60}, {720, 60}, {120, 180}, {240, 180},
        {360, 180}, {480, 180}, {600, 180}, {720, 180},
        {120, 300}, {240, 300}, {360, 300}, {480, 300},
        {600, 300}, {720, 300}, {120, 415}, {240, 415},
        {360, 415}, {480, 415}, {600, 415}, {720, 415},
        {120, 530}, {240, 530}, {360, 530}, {480, 530},
        {600, 530}, {720, 530}, {120, 645}, {240, 645}
    };

    for (int i = 0; i < numDestructibleBlocks; ++i) {
        destructibleBlocks[i].setSize(Vector2f(40.f * 0.5f, 40.f * 0.5f)); // Setting block size
        destructibleBlocks[i].setTexture(&destructibleBlockTexture);
        destructibleBlocks[i].setPosition(destructibleBlockPositions[i]);
        destructibleBlocks[i].setScale(2.7f, 2.7f);
    }

    // Enemy initialization
    Enemy enemies[MAX_ENEMIES] = {
        Enemy(120, 120, 50), Enemy(240, 240, 50), Enemy(360, 360, 50),
        Enemy(480, 480, 50), Enemy(600, 600, 50), Enemy(120, 480, 50),
        Enemy(240, 360, 50), Enemy(360, 240, 50), Enemy(480, 120, 50),
        Enemy(600, 10, 50)
    };
    int numEnemies = 10;

    Bomb bombs[MAX_BOMBS];
    int bombIndex = 0;
    Clock clock;

    // Remaining bombs
    int remainingBombs = MAX_BOMBS;

    // Bomb count text 
    Text bombCountText;
    bombCountText.setFont(font);
    bombCountText.setCharacterSize(30);
    bombCountText.setFillColor(Color::White);
    bombCountText.setPosition(640, 10);

    Text exitText("EXIT", font1, 20);
    exitText.setFillColor(Color::White);
    exitText.setPosition(360, 300);

    // Music setup
    Music backgroundMusic;
    if (!backgroundMusic.openFromFile("D:/VS/SumAssign 4/music.ogg")) {
        cout << "no music";
        return -1;
    }
    backgroundMusic.setLoop(true);
    backgroundMusic.play();
    
    // sound effect setup
    SoundBuffer blastBuffer;
    if (!blastBuffer.loadFromFile("D:/VS/SumAssign 4/tha.ogg")) {
        return -1;
    }
    Sound blastSound;
    blastSound.setBuffer(blastBuffer);
    blastSound.setVolume(100);

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }
            // self explanatory
            if (gameState == MENU) {
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Enter) {
                    gameState = GAME;
                }
                else if (event.type == Event::KeyPressed && event.key.code == Keyboard::L) {
                    loadGameState(player, enemies, numEnemies, bombs, MAX_BOMBS, destructibleBlocks, numDestructibleBlocks);
                    gameState = GAME;
                }
            }

            if (gameState == GAME) {
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Space) {
                    if (remainingBombs > 0) {
                        bombs[bombIndex].place(player.getPosition().x, player.getPosition().y);
                        bombIndex = (bombIndex + 1) % MAX_BOMBS;
                        remainingBombs--;
                    }
                    if (remainingBombs == 0) {
                        gameState = GAME_OVER;
                    }
                }
                // fo rthe saving the game state in the gamestate
                else if (event.type == Event::KeyPressed && event.key.code == Keyboard::S) {
                    saveGameState(player, enemies, numEnemies, bombs, MAX_BOMBS, destructibleBlocks, numDestructibleBlocks);
                    gameState = MENU;
                }
            }
        }

        if (gameState == GAME) {
            Time deltaTime = clock.restart();
            player.update(deltaTime.asSeconds(), window, blocks, numBlocks, destructibleBlocks, numDestructibleBlocks);

            for (int i = 0; i < numEnemies; ++i) {
                enemies[i].update(deltaTime.asSeconds(), window, blocks, numBlocks, destructibleBlocks, numDestructibleBlocks);
            }

            // sound effect on the bomb blast 
            for (int i = 0; i < MAX_BOMBS; i++) {
                bombs[i].update(deltaTime.asSeconds());
                if (bombs[i].hasExploded() && bombs[i].isActive()) {
                    blastSound.play();

                    bombs[i].checkBlockDestruction(destructibleBlocks, numDestructibleBlocks);
                    if (checkPlayerInBlast(player, bombs, MAX_BOMBS)) {
                        gameState = GAME_OVER;
                    }
                    checkEnemyInBlast(enemies, numEnemies, bombs, MAX_BOMBS);
                }
            }

            if (checkPlayerCollisionWithEnemies(player, enemies, numEnemies)) {
                gameState = GAME_OVER;
            }

            if (checkPlayerCollisionWithExit(player, exitText)) {
                gameState = GAME_WIN;
            }

            // bomb count 
            stringstream ss;
            ss << "Bombs: " << remainingBombs;
            bombCountText.setString(ss.str());
        }

        window.clear();

        if (gameState == MENU) {
            window.draw(menuBombSprite);
            window.draw(bomber);
            window.draw(man);
            window.draw(startGame);
            window.draw(loadGame);
            window.draw(by);
            window.draw(name);
        }
        else if (gameState == GAME) {
            window.draw(gameBackgroundSprite);

            for (int i = 0; i < numBlocks; ++i) {
                window.draw(blocks[i]);
            }
            window.draw(exitText);

            for (int i = 0; i < numDestructibleBlocks; ++i) {
                window.draw(destructibleBlocks[i]);
            }

            for (int i = 0; i < MAX_BOMBS; ++i) {
                bombs[i].draw(window);
            }

            for (int i = 0; i < numEnemies; ++i) {
                enemies[i].draw(window);
            }

            player.draw(window);

            window.draw(bombCountText);
        }
        else if (gameState == GAME_OVER) {
            window.draw(gameo);
            window.draw(gameOverText);
            window.draw(skullo);
        }
        else if (gameState == GAME_WIN) {
            window.draw(gameo);
            window.draw(gameWinText);
            window.draw(partyPopperSprite);
        }

        window.display();
    }

    return 0;
}
