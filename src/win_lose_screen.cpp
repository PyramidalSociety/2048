#include <raylib.h>
#include <filesystem>
#include "../includes/win_lose_screen.hpp"
#include "../includes/button.hpp"

int LoseScreen() {
    Color BgColor = {18, 18, 18, 255}, TitleBg = {31, 31, 31, 255}, TitleFontColor = {57, 255, 20, 255};

    TextRec title("You lost!", GetScreenWidth() / 2.0f, GetScreenHeight() / 3.0f, 80, TitleBg, TitleFontColor);

    std::filesystem::path workingDir = std::filesystem::current_path();

    Button retry((workingDir / "textures/retry.png").c_str(), GetScreenWidth() / 3.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);
    Button exit((workingDir / "textures/exit.png").c_str(), 2 * GetScreenWidth() / 3.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);

    int option = 0;

    while(!WindowShouldClose() && !option) {
        BeginDrawing();

        ClearBackground(BgColor);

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
    Color BgColor = {18, 18, 18, 255}, TitleBg = {31, 31, 31, 255}, TitleFontColor = {57, 255, 20, 255};

    TextRec title("You won!", GetScreenWidth() / 2.0f, GetScreenHeight() / 3.0f, 80, TitleBg, TitleFontColor);

    std::filesystem::path workingDir = std::filesystem::current_path();

    Button continueBtn((workingDir / "textures/continue.png").c_str(), GetScreenWidth() / 4.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);
    Button retry((workingDir / "textures/retry.png").c_str(), 2 * GetScreenWidth() / 4.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);
    Button exit((workingDir / "textures/exit.png").c_str(), 3 * GetScreenWidth() / 4.0f, 2 * GetScreenHeight() / 3.0f, 200, 200);

    int option = 0;

    while(!WindowShouldClose() && !option) {
        BeginDrawing();

        ClearBackground(BgColor);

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
    Color BgColor = {18, 18, 18, 255}, TitleBg = {31, 31, 31, 255}, FontColor = {57, 255, 20, 255}, ButtonBg = {45, 45, 45, 255}, ButtonFontColor = {224, 224, 224, 255}, ButtonHoverBg = {57, 255, 20, 255}, ButtonHoverFont = {18, 18, 18, 255};

    TextRec title("2048", GetScreenWidth() / 2.0f, GetScreenHeight() / 5.0f, 150, TitleBg, FontColor);

    TextButton start("Start game", GetScreenWidth() / 2.0f, 3 * GetScreenHeight() / 5.0f, 80, ButtonBg, ButtonHoverBg, ButtonFontColor, ButtonHoverFont);
    TextButton exit("Exit", GetScreenWidth() / 2.0f, 4 * GetScreenHeight() / 5.0f, 80, ButtonBg, ButtonHoverBg, ButtonFontColor, ButtonHoverFont);

    int shouldStart = 0;

    while(!WindowShouldClose() && !shouldStart) {
        BeginDrawing();

        ClearBackground(BgColor);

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