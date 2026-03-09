#include <raylib.h>
#include "player.h"
#include "enemy.h"
#include "config.h"

void checkBullets(Player player)
{

    // for (Bullet &b : Enemy::GetBullets())
    // {
    //     DrawCircleV(b.position, BULLET_SIZE, RED);
    // }
}

int main()
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "STAR WARS Game");
    SetTargetFPS(60);

    Player player({400, 300}, PLAYER_SPEED, LoadTexture("icons/player.png"));
    Enemy enemies[ENEMIES_NUM];

    while (!WindowShouldClose())
    {
        player.Update();
        for (int i = 0; i < ENEMIES_NUM; i++)
        {
            enemies[i].Update(player.getPosition());
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        for (int i = 0; i < ENEMIES_NUM; i++)
        {
            enemies[i].Draw();
        }

        player.Draw();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
