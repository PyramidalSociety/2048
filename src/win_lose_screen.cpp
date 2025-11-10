#include <raylib.h>
#include <filesystem>
#include "../includes/win_lose_screen.hpp"
#include "../includes/button.hpp"

int LoseScreen() {
    Vector2 posTitle = {(GetScreenWidth() - MeasureText("You lost!", 80)) / 2.0f, GetScreenHeight() / 3.0f - 40};
    std::filesystem::path workingDir = std::filesystem::current_path();

    Button exit((workingDir / "textures/exit.png").c_str(), 2 * GetScreenWidth() / 3.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);
    Button retry((workingDir / "textures/retry.png").c_str(), GetScreenWidth() / 3.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);

    int option = 0;

    while(!WindowShouldClose() && !option) {
        BeginDrawing();

        ClearBackground(WHITE);

        DrawRectangleRounded(Rectangle{posTitle.x - 20, posTitle.y - 20, MeasureText("You lost!", 80) + 40.f, 120}, 0.5, 1, GREEN);
        DrawText("You lost!", posTitle.x, posTitle.y, 80, BLACK);

        exit.Draw();
        retry.Draw();

        if(retry.IsClicked())
            option = 1;

        if(exit.IsClicked())
            option = 2;

        EndDrawing();
    }

    if(option == 0)
        option = 2;

    return option;
}