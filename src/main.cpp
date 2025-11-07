#include <filesystem>
#include "../includes/game2048.hpp"
#include "../includes/button.hpp"

int main() {
    InitWindow(1300, 1000, "2048");
    SetTargetFPS(60);

    Game2048 game;

    std::filesystem::path workingDir = std::filesystem::current_path();
    UndoButton Undo((workingDir / "textures/undo.png").c_str(), (workingDir / "textures/undo_gray.png").c_str(), 1150, 500, 200, 200);

    while(!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(WHITE);

        game.Update();

        if(Undo.IsClicked())
            game.Undo();

        game.Draw();
        Undo.Draw(game.GetUndo());

        EndDrawing();
    }

    CloseWindow();
}