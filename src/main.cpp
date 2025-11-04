#include <raylib.h>

int main(){
    InitWindow(1250, 1000, "2048");
    SetTargetFPS(60);

    while(!WindowShouldClose()){
        BeginDrawing();

        ClearBackground(BLACK);
        DrawRectangle(0, 0, 1000, 1000, WHITE);
        

        EndDrawing();
    }

    CloseWindow();
}