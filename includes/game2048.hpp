#pragma once

#include <raylib.h>
#include <vector>

class Game2048{
private:
    int grid[4][4], last[4][4];
    int target=11;
    int len=1000;
    bool avalableUndo=false;
    Color tileColor[17];

    void Put2OnRandomPos(int[4][4]);
    std::vector<int> Reduce(std::vector<int>);
    void DrawTile(int midX, int midY, int dimRec, const char* text);
    void GenerateColors();
    void UpdateUp(int[4][4], int[4][4]);
    void UpdateDown(int[4][4], int[4][4]);
    void UpdateLeft(int[4][4], int[4][4]);
    void UpdateRight(int[4][4], int[4][4]);

public:
    Game2048();

    void Draw();
    void ContinueGame();
};