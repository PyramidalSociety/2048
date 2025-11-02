#include <raylib.h>

int main(){
    InitWindow(1300, 900, "2048");
    SetTargetFPS(60);

    while(!WindowShouldClose()){
        BeginDrawing();

        ClearBackground(BLACK);
        DrawText("First commit", GetScreenWidth()/2.0-MeasureText("First commit", 80)/2.0, GetScreenHeight()/2.0-40, 80, WHITE);

        EndDrawing();
    }

    CloseWindow();
}