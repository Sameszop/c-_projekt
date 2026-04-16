#include <raylib.h>
#include "player.h"
#include "enemy.h"
#include "config.h"
#include <algorithm>
#include <iostream>

int main()
{

    InitWindow(0, 0, "STAR WARS Game");
    initValues();
    // IMPORTANT: wait until window exists

    InitAudioDevice();

    Music music = LoadMusicStream("icons/Star_Wars_Main_Theme_Song.mp3");
    PlayMusicStream(music);
    SetMusicVolume(music, 1.0f);

    SetWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    SetWindowPosition(0, 0);

    ToggleFullscreen();
    Texture2D background = LoadTexture("icons/background.png");

    Player player(PLAYER_WIDTH, PLAYER_SPEED, LoadTexture("icons/player_white.png"));
    std::vector<Enemy> enemies;
    for (int i = 0; i < ENEMIES_NUM; i++)
    {
        Vector2 pos = {
            (float)GetRandomValue(0, WINDOW_WIDTH),
            (float)GetRandomValue(0, WINDOW_HEIGHT)};

        enemies.push_back(Enemy(pos, LoadTexture("icons/enemy_white.png")));
    }

    while (!WindowShouldClose())
    {
        UpdateMusicStream(music);

        for (int i = 0; i < ENEMIES_NUM; i++)
        {
            enemies[i].Update(player);
        }

        BeginDrawing();
        
        // Draw background FIRST
        DrawTexture(background, 0, 0, WHITE);
        player.Update(GetFrameTime());
        DrawLives();
        // Then draw everything else on top
        for (int i = 0; i < ENEMIES_NUM; i++)
        {
            enemies[i].Draw();
        }
        
        EndDrawing();

        if (player.getLives() <= 0)
        {
            std::cout << "Game Over" << std::endl;
            break;
        }
    }
    UnloadMusicStream(music);
    CloseAudioDevice();
    UnloadTexture(background); // cleanup
    CloseWindow();
    return 0;
}
