#include <raylib.h>
#include <filesystem>
#include "../includes/win_lose_screen.hpp"
#include "../includes/button.hpp"

int LoseScreen() {
    TextRec title("You lost!", GetScreenWidth() / 2.0f, GetScreenHeight() / 3.0f, 80, GREEN, BLACK);

    std::filesystem::path workingDir = std::filesystem::current_path();

    Button retry((workingDir / "../textures/retry.png").c_str(), GetScreenWidth() / 3.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);
    Button exit((workingDir / "../textures/exit.png").c_str(), 2 * GetScreenWidth() / 3.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);

    int option = 0;

    while(!WindowShouldClose() && !option) {
        BeginDrawing();

        ClearBackground(WHITE);

        title.Draw();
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

int WinScreen() {
    TextRec title("You won!", GetScreenWidth() / 2.0f, GetScreenHeight() / 3.0f, 80, GREEN, BLACK);

    std::filesystem::path workingDir = std::filesystem::current_path();

    Button continueBtn((workingDir / "../textures/continue.png").c_str(), GetScreenWidth() / 4.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);
    Button retry((workingDir / "../textures/retry.png").c_str(), 2 * GetScreenWidth() / 4.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);
    Button exit((workingDir / "../textures/exit.png").c_str(), 3 * GetScreenWidth() / 4.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);

    int option = 0;

    while(!WindowShouldClose() && !option) {
        BeginDrawing();

        ClearBackground(WHITE);

        title.Draw();
        continueBtn.Draw();
        retry.Draw();
        exit.Draw();

        if(retry.IsClicked())
            option = 1;

        if(exit.IsClicked())
            option = 2;

        if(continueBtn.IsClicked())
            option = 3;

        EndDrawing();
    }

    if(option == 0)
        option = 2;

    return option;
}

bool StartScreen() {
    TextRec title("2048", GetScreenWidth() / 2.0f, GetScreenHeight() / 5.0f, 120, GREEN, BLACK);

    TextButton start("Start game", GetScreenWidth() / 2.0f, 3 * GetScreenHeight() / 5.0f, 80, GREEN, DARKGREEN, BLACK);
    TextButton exit("Exit", GetScreenWidth() / 2.0f, 4 * GetScreenHeight() / 5.0f, 80, GREEN, DARKGREEN, BLACK);

    int shouldStart = 0;

    while(!WindowShouldClose() && !shouldStart) {
        BeginDrawing();

        ClearBackground(WHITE);

        title.Draw();
        start.Draw();
        exit.Draw();

        if(start.IsClicked())
            shouldStart = 1;

        if(exit.IsClicked())
            shouldStart = 2;

        EndDrawing();
    }

    if(shouldStart == 2)
        shouldStart = 0;

    return shouldStart;
}