#include "config.h"
#include <string>
#include <raylib.h>
#include <iostream>


int WINDOW_WIDTH = 1;
int WINDOW_HEIGHT = 1;
const int PLAYER_LIVES_START = 5;
const float HITBOX_SIZE = 80.0f;
const float BULLET_SIZE = 10;
const float BULLET_SPEED = 100.0f;
const float PLAYER_SPEED = 600.0f;
const Vector2 PLAYER_WIDTH = {400, 300};
const std::string ICON_PATH = "";

const int ENEMIES_NUM = 3;

void initValues() {
    std::cout << "TEST" << std::endl;
    int monitor = GetCurrentMonitor();

    WINDOW_WIDTH = GetMonitorWidth(monitor);
    WINDOW_HEIGHT = GetMonitorHeight(monitor);
}