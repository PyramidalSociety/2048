#include <raylib.h>
#include "../includes/game2048.hpp"
int main(){
    InitWindow(1250, 1000, "2048");
    SetTargetFPS(60);

    Game2048 game;

    while(!WindowShouldClose()){
        BeginDrawing();

        ClearBackground(BLACK);
        
        game.Update();
        game.Draw();
        
        EndDrawing();
    }

    CloseWindow();
}