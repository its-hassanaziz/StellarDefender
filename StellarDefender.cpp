#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <string>

const int PW_POWERUP = 0;
const int PW_FIRE = 1;
const int PW_DANGER = 2;
const int PW_LIVES = 3;

const int ENEMY_ALPHA = 0;
const int ENEMY_BETA = 1;
const int ENEMY_GAMMA = 2;
const int ENEMY_MONSTER = 3;
const int ENEMY_DRAGON = 4;

using namespace sf;
using namespace std;


bool checkCircleCollision(Vector2f p1, float r1, Vector2f p2, float r2) {
    float dx = p1.x - p2.x;
    float dy = p1.y - p2.y;
    float distance = sqrt(dx * dx + dy * dy);
    return distance < (r1 + r2);
}

string getBadge(int s) {
    if (s < 500) return "Rookie";
    if (s < 1500) return "Novice";
    if (s < 3000) return "Fighter";
    if (s < 5000) return "Veteran";
    if (s < 10000) return "Master";
    return "Legend";
}

#include "GameEngine.h"

int main() {

    GameEngine game;

    game.run();

    return 0;
}