#include "player.h"
#include "config.h"

#include <cmath> // for sqrt
Player::Player(Vector2 startPos, float speed,Texture2D playerIcon)
    : position(startPos), moveSpeed(speed), size(32.0f)
{
    icon = playerIcon;
}
void Player::Update()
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
}

void Player::Draw() const
{
    Rectangle source = {
        0.0f,
        0.0f,
        (float)icon.width,
        (float)icon.height
    };

    Rectangle dest = {
        position.x,
        position.y,
        HITBOX_SIZE,
        HITBOX_SIZE
    };

    DrawTexturePro(
        icon,
        source,
        dest,
        { 0.0f, 0.0f },   // origin (top-left)
        0.0f,
        WHITE            // use WHITE unless you *want* tinting
    );
}

Vector2 Player::getPosition()
{
    return position;
}
