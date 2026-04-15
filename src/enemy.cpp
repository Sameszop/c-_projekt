#include "enemy.h"
#include "config.h"
#include "player.h"
#include <cmath>
#include <iostream>

Enemy::Enemy(Vector2 startPos, Texture2D enemyIcon)
    : position(startPos),
      size(32.0f),
      moveSpeed(80.0f),
      lives(3),
      shootTimer(0.0f),
      baseShootInterval(1.5f),
      shootInterval(1.5f),
      dirChangeTimer(0.0f)
{
    moveDir = {0.0f, 0.0f};
    icon = enemyIcon;
}


std::vector<Bullet> &Enemy::GetBullets()
{
    static std::vector<Bullet> bullets;
    return bullets;
}

void Enemy::Update(Player player)
{
    Vector2 playerPos = player.getPosition();
    float dt = GetFrameTime() * 2;

    // --- Irregular movement ---
    dirChangeTimer -= dt;
    if (dirChangeTimer <= 0.0f)
    {
        moveDir.x = GetRandomValue(-100, 100) / 100.0f;
        moveDir.y = GetRandomValue(-100, 100) / 100.0f;
        dirChangeTimer = GetRandomValue(20, 60) / 10.0f;
    }

    // normalize
    float len = std::sqrt(moveDir.x * moveDir.x + moveDir.y * moveDir.y);
    if (len > 0)
    {
        moveDir.x /= len;
        moveDir.y /= len;
    }

    position.x += moveDir.x * moveSpeed * dt;
    position.y += moveDir.y * moveSpeed * dt;

    if (position.x < 0 || position.x > WINDOW_WIDTH - size)
        moveDir.x = -moveDir.x;
    if (position.y < 0 || position.y > WINDOW_HEIGHT - size)
        moveDir.y = -moveDir.y;

    // --- Shooting ---
    shootTimer += dt;
    if (shootTimer >= shootInterval)
    {
        Vector2 dir = {playerPos.x - position.x, playerPos.y - position.y};
        float dlen = std::sqrt(dir.x * dir.x + dir.y * dir.y);
        if (dlen > 0)
        {
            dir.x /= dlen;
            dir.y /= dlen;
        }

        Bullet b;
        b.position = {position.x + size / 2, position.y + size / 2};
        b.velocity = {dir.x * BULLET_SPEED, dir.y * BULLET_SPEED};
        GetBullets().push_back(b);

        shootTimer = 0.0f;
        shootInterval = baseShootInterval;
    }

    // --- Update bullets ---
    for (auto it = GetBullets().begin(); it != GetBullets().end();)
    {
        it->position.x += it->velocity.x * dt;
        it->position.y += it->velocity.y * dt;

        Rectangle playerRect = {
            playerPos.x,
            playerPos.y,
            PLAYER_WIDTH.x,
            PLAYER_WIDTH.y};

        Rectangle bulletRect = {
            it->position.x,
            it->position.y,
            BULLET_SIZE,
            BULLET_SIZE};

        if (CheckCollisionRecs(playerRect, bulletRect) && !player.isInAnimation())
        {
            player.LoseLife();
            

            it = GetBullets().erase(it); 
        }
        else
        {
            ++it;
        }
    }
}
void Enemy::Draw()
{
    Rectangle source = {
        0.0f,
        0.0f,
        (float)icon.width,
        (float)icon.height};

    Rectangle dest = {
        position.x,
        position.y,
        HITBOX_SIZE,
        HITBOX_SIZE};

DrawTexturePro(icon, source, dest, {0,0}, 0.0f, WHITE);
    for (const Bullet &b : GetBullets())
    {
        DrawCircleV(b.position, BULLET_SIZE, RED);
    }
}
