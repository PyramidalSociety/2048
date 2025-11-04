#pragma once

#include <raylib.h>
#include <vector>

class Game2048{
private:
    int grid[4][4], last[4][4];
    int target=11;
    float len=1000;
    bool avalableUndo=false;
    Color tileColor[17];
    void GenerateColors();

    void Put2OnRandomPos(int[4][4]);
    std::vector<int> Reduce(std::vector<int>);
    void DrawTile(float, float, float, float, const char*, int);

    void UpdateUp(int[4][4], int[4][4]);
    void UpdateDown(int[4][4], int[4][4]);
    void UpdateLeft(int[4][4], int[4][4]);
    void UpdateRight(int[4][4], int[4][4]);

    bool activeUp=true, activeDown=true, activeLeft=true, activeRight=true;

public:
    Game2048();

    void Draw();
    void ContinueGame();
    void Update();
};