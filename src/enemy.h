#pragma once
#include "raylib.h"
#include "player.h"
#include <vector>

struct Bullet
{
    Vector2 position;
    Vector2 velocity;
};

class Enemy
{
public:
    Enemy(Vector2 startPos, Texture2D enemyIcon);
    
    void Update(Vector2 playerPos);
    void Draw();
    void LoseLife();

    std::vector<Bullet>& GetBullets();
    Enemy();
    
private:
    Vector2 position;
    Vector2 moveDir;
    Texture2D icon;
    float size;
    float moveSpeed;

    int lives;

    // shooting
    float shootTimer;
    float shootInterval;
    float baseShootInterval;

    // movement randomness
    float dirChangeTimer;
};
