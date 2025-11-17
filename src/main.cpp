#include <raylib.h>
#include "../includes/gameplay.hpp"
#include "../includes/win_lose_screen.hpp"

int main() {
    InitWindow(1250, 1000, "2048");
    SetTargetFPS(60);

    int shouldStart = StartScreen();

    if(shouldStart) {
        bool retry = 1;
        while(retry)
            retry = gameplay();
    }

    CloseWindow();
}