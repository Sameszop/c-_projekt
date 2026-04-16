#pragma once
#include <raylib.h>

class Player
{
public:
    Player(Vector2 startPos, float speed, Texture2D playerIcon);

    void Update(float deltaTime);
    void Draw(float deltaTime);
    int getLives();
    void LoseLife();
    Vector2 getPosition();

    bool isInAnimation();

private:
    Texture2D icon;
    Vector2 position;
    float moveSpeed;
    float size;
    // int lives;
};
void DrawLives();
