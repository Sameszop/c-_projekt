#include "player.h"
#include "config.h"

#include <cmath>
#include <iostream>

bool inAnimation = false;
float alpha = 1.0f;
float animationTime = 0.0f;
int lives = PLAYER_LIVES_START;

Player::Player(Vector2 startPos, float speed, Texture2D playerIcon)
    : position(startPos), moveSpeed(speed), size(32.0f), icon(playerIcon)
{
}
void Player::Update(float deltaTime)
{
    Vector2 direction = {0, 0};

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
        direction.y -= 1;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
        direction.y += 1;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        direction.x -= 1;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        direction.x += 1;

    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (length > 0.0f)
    {
        direction.x /= length;
        direction.y /= length;

        position.x += direction.x * moveSpeed * GetFrameTime();
        position.y += direction.y * moveSpeed * GetFrameTime();
    }
    if (position.x < 0)
        position.x = 0;
    if (position.y < 0)
        position.y = 0;
    if (position.x > WINDOW_WIDTH - size)
        position.x = WINDOW_WIDTH - size;
    if (position.y > WINDOW_HEIGHT - size)
        position.y = WINDOW_HEIGHT - size;

    Draw(deltaTime);
}

void Player::Draw(float deltaTime)
{
    if (inAnimation)
    {
        animationTime += deltaTime;

        // blinking effect
        alpha = (sinf(animationTime * 20.0f) + 1.0f) / 2.0f;

        if (animationTime >= 1.0f) // animation lasts 1 second
        {
            inAnimation = false;
            alpha = 1.0f; // reset
            animationTime = 0;
        }
    }
    Color tint = Fade(WHITE, alpha);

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

    DrawTexturePro(
        icon,
        source,
        dest,
        {0.0f, 0.0f},
        0.0f,
        tint);
}
int Player::getLives()
{
    return lives;
}
Vector2 Player::getPosition()
{
    return position;
}
bool Player::isInAnimation()
{
    return inAnimation;
}

void Player::LoseLife()
{
    inAnimation = true;

    lives -= 1;
    std::cout << lives << std::endl;

    alpha = (sinf(0.5 * 20.0f) + 1.0f) / 2.0f;
}


void DrawLives()
{
    std::string text = "Lives: " + std::to_string(lives);

    int fontSize = 20;
    int padding = 20;

    int textWidth = MeasureText(text.c_str(), fontSize);

    int x = WINDOW_WIDTH - textWidth - padding;
    int y = WINDOW_HEIGHT - fontSize - padding;

    // optional shadow for readability
    DrawText(text.c_str(), x + 2, y + 2, fontSize, BLACK);
    DrawText(text.c_str(), x, y, fontSize, WHITE);
}