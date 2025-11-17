#include <raylib.h>
#include <filesystem>
#include "../includes/win_lose_screen.hpp"
#include "../includes/button.hpp"
#include "../includes/background.hpp"

int LoseScreen() {
    Color TitleBg = {31, 31, 31, 255}, TitleFontColor = {57, 255, 20, 255};

    TextRec title("You lost!", GetScreenWidth() / 2.0f, GetScreenHeight() / 3.0f, 80, TitleBg, TitleFontColor);

    std::filesystem::path workingDir = std::filesystem::current_path();

    Background background((workingDir / "textures/background.png").c_str());

    Button retry((workingDir / "textures/retry.png").c_str(), GetScreenWidth() / 3.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);
    Button exit((workingDir / "textures/exit.png").c_str(), 2 * GetScreenWidth() / 3.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);

    int option = 0;

    while(!WindowShouldClose() && !option) {
        BeginDrawing();

        background.Draw();

        title.Draw();
        exit.Draw();
        retry.Draw();

        if(retry.IsClicked() || IsKeyPressed(KEY_R))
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
    Color TitleBg = {31, 31, 31, 255}, TitleFontColor = {57, 255, 20, 255};

    TextRec title("You won!", GetScreenWidth() / 2.0f, GetScreenHeight() / 3.0f, 80, TitleBg, TitleFontColor);

    std::filesystem::path workingDir = std::filesystem::current_path();

    Background background((workingDir / "textures/background.png").c_str());

    Button continueBtn((workingDir / "textures/continue.png").c_str(), GetScreenWidth() / 4.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);
    Button retry((workingDir / "textures/retry.png").c_str(), 2 * GetScreenWidth() / 4.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);
    Button exit((workingDir / "textures/exit.png").c_str(), 3 * GetScreenWidth() / 4.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);

    int option = 0;

    while(!WindowShouldClose() && !option) {
        BeginDrawing();

        background.Draw();

        title.Draw();
        continueBtn.Draw();
        retry.Draw();
        exit.Draw();

        if(retry.IsClicked() || IsKeyPressed(KEY_R))
            option = 1;

        if(exit.IsClicked())
            option = 2;

        if(continueBtn.IsClicked() || IsKeyPressed(KEY_ENTER))
            option = 3;

        EndDrawing();
    }

    if(option == 0)
        option = 2;

    return option;
}

bool StartScreen() {
    Color TitleBg = {31, 31, 31, 255}, TitleFontColor = {57, 255, 20, 255}, ButtonBg = {45, 45, 45, 255}, ButtonFontColor = {224, 224, 224, 255}, ButtonHoverBg = {57, 255, 20, 255}, ButtonHoverFont = {18, 18, 18, 255};

    std::filesystem::path workingDir = std::filesystem::current_path();

    Background background((workingDir / "textures/background.png").c_str());

    TextRec title("2048", GetScreenWidth() / 2.0f, GetScreenHeight() / 5.0f, 150, TitleBg, TitleFontColor);

    TextButton start("Start game", GetScreenWidth() / 2.0f, 3 * GetScreenHeight() / 5.0f, 80, ButtonBg, ButtonHoverBg, ButtonFontColor, ButtonHoverFont);
    TextButton exit("Exit", GetScreenWidth() / 2.0f, 4 * GetScreenHeight() / 5.0f, 80, ButtonBg, ButtonHoverBg, ButtonFontColor, ButtonHoverFont);

    int shouldStart = 0;

    while(!WindowShouldClose() && !shouldStart) {
        BeginDrawing();

        background.Draw();

        title.Draw();
        start.Draw();
        exit.Draw();

        if(start.IsClicked() || IsKeyPressed(KEY_ENTER))
            shouldStart = 1;

        if(exit.IsClicked())
            shouldStart = 2;

        EndDrawing();
    }

    if(shouldStart == 2)
        shouldStart = 0;

    return shouldStart;
}