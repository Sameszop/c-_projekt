#pragma once
#include <raylib.h>

class Player
{
public:
    Player(Vector2 startPos, float speed, Texture2D playerIcon);

    void Update();
    void Draw() const;
    Vector2 getPosition();

private:
    Texture2D icon;
    Vector2 position;
    float moveSpeed;
    float size;
};
