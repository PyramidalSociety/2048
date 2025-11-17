#include <raylib.h>
#include <filesystem>
#include "../includes/game2048.hpp"
#include "../includes/button.hpp"
#include "../includes/win_lose_screen.hpp"

bool gameplay() {
    Game2048 game;

    Color BgColor = {18, 18, 18, 255};
    Color ScoreBg = {31, 31, 31, 255}, ScoreFontColor = {57, 255, 20, 255};

    ScoreTxt score(1000 + (GetScreenWidth() - 1000) / 2.0f, GetScreenHeight() / 6.0f, 60, ScoreBg, ScoreFontColor);

    std::filesystem::path workingDir = std::filesystem::current_path();
    UndoButton undo((workingDir / "textures/undo.png").c_str(), (workingDir / "textures/undo_gray.png").c_str(), 1000 + (GetScreenWidth() - 1000) / 2.0f, 3 * GetScreenHeight() / 6.0f, 150, 150);
    Button retry((workingDir / "textures/retry.png").c_str(), 1000 + (GetScreenWidth() - 1000) / 2.0f, 4 * GetScreenHeight() / 6.0f, 150, 150);
    Button exit((workingDir / "textures/exit.png").c_str(), 1000 + (GetScreenWidth() - 1000) / 2.0f, 5 * GetScreenHeight() / 6.0f, 150, 150);

    int option = 0;

    while(!WindowShouldClose() && !option) {
        if(game.checkLose())
            option = LoseScreen();

        if(game.checkWin())
            option = WinScreen();

        if(option == 3) {
            game.continueGame();
            option = 0;
        }

        if(option != 0)
            break;

        BeginDrawing();

        ClearBackground(BgColor);

        game.Update();

        if(undo.IsClicked() || IsKeyPressed(KEY_Z))
            game.Undo();

        game.Draw();
        score.Draw(game.getScore());
        undo.Draw(game.GetUndo());
        retry.Draw();
        exit.Draw();

        if(retry.IsClicked() || IsKeyPressed(KEY_R))
            option = 1;

        if(exit.IsClicked())
            option = 2;

        game.UpdateAnim(GetFrameTime());

        EndDrawing();
    }

    if(option == 0 || option == 2)
        return false;

    return true;
}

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