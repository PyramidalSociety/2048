#pragma once

#include <raylib.h>
#include <vector>

class Game2048 {
private:
    int grid[4][4], last[4][4];
    int target = 11;
    int score = 0;
    int lastScore = 0;
    float len = 1000;
    bool availableUndo = false;
    Color tileColor[17], tileFontColor[17];
    void GenerateColors();

    void Put2OnRandomPos(int currGrid[4][4]);
    std::vector<int> Reduce(std::vector<int> v);
    void DrawTile(float midX, float midY, float tileDim, float fontSize, const char* text, int valTile);

    void UpdateUp(int currGrid[4][4]);
    void UpdateDown(int currGrid[4][4]);
    void UpdateLeft(int currGrid[4][4]);
    void UpdateRight(int currGrid[4][4]);
    bool verifyChanged(int newGrid[4][4]);

    Vector2 nextPos[4][4];
    float defaultAnim = 0.15;
    float animTimer = 0;
public:
    Game2048();

    void Draw();
    void Update();
    void UpdateAnim(float frameTime);
    bool GetUndo();
    void Undo();

    bool checkLose();
    bool checkWin();
    void continueGame();

    int getScore();
};