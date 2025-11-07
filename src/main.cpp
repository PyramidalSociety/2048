#include <raylib.h>
#include "../includes/game2048.hpp"
#include "../includes/button.hpp"
int main() {
    InitWindow(1400, 1000, "2048");
    SetTargetFPS(60);

    Game2048 game;

    Button Undo("../textures/undo_gray.png", 1200, 500, 200, 200);

    while(!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(BLACK);

        game.Update();
        game.Draw();

        Undo.Draw();

        EndDrawing();
    }

    CloseWindow();
}