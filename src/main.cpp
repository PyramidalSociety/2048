#include <raylib.h>
#include <filesystem>
#include "../includes/game2048.hpp"
#include "../includes/button.hpp"
#include "../includes/win_lose_screen.hpp"

bool gameplay() {
    Game2048 game;

    std::filesystem::path workingDir = std::filesystem::current_path();
    UndoButton Undo((workingDir / "textures/undo.png").c_str(), (workingDir / "textures/undo_gray.png").c_str(), 1150, 500, 200, 200);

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

        ClearBackground(WHITE);

        game.Update();

        if(Undo.IsClicked() || IsKeyDown(KEY_Z))
            game.Undo();

        game.Draw();
        Undo.Draw(game.GetUndo());

        EndDrawing();
    }

    if(option == 0 || option == 2)
        return false;

    return true;
}

int main() {
    InitWindow(1300, 1000, "2048");
    SetTargetFPS(60);

    bool retry = 1;
    while(retry)
        retry = gameplay();

    CloseWindow();
}