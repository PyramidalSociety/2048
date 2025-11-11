#pragma once

#include <raylib.h>
#include <vector>

class Game2048 {
private:
    int grid[4][4], last[4][4];
    int target = 11;
    float len = 1000;
    bool availableUndo = false;
    Color tileColor[17];
    void GenerateColors();

    void Put2OnRandomPos(int currGrid[4][4]);
    std::vector<int> Reduce(std::vector<int> v);
    void DrawTile(float midX, float midY, float tileDim, float fontSize, const char* text, int valTile);

    void UpdateUp(int currGrid[4][4], int newGrid[4][4]);
    void UpdateDown(int currGrid[4][4], int newGrid[4][4]);
    void UpdateLeft(int currGrid[4][4], int newGrid[4][4]);
    void UpdateRight(int currGrid[4][4], int newGrid[4][4]);

    bool activeUp = true, activeDown = true, activeLeft = true, activeRight = true;
public:
    Game2048();

    void Draw();
    void Update();

    bool GetUndo();
    void Undo();

    bool checkLose();
    bool checkWin();
    void continueGame();
};