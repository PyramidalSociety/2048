#include <raylib.h>
#include <vector>
#include <utility>

#include "../includes/game2048.hpp"

Game2048::Game2048() {
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++)
            grid[i][j] = 0;
    }

    Put2OnRandomPos(grid);
    Put2OnRandomPos(grid);
    GenerateColors();
}

void Game2048::GenerateColors() {
    tileColor[0] = {205, 193, 180, 255};
    tileColor[1] = {238, 228, 218, 255};
    tileColor[2] = {237, 224, 200, 255};
    tileColor[3] = {242, 177, 121, 255};
    tileColor[4] = {245, 149, 99, 255};
    tileColor[5] = {246, 124, 95, 255};
    tileColor[6] = {246, 94, 59, 255};
    tileColor[7] = {237, 207, 114, 255};
    tileColor[8] = {237, 204, 97, 255};
    tileColor[9] = {237, 200, 80, 255};
    tileColor[10] = {237, 197, 63, 255};
    tileColor[11] = {237, 194, 46, 255};
    tileColor[12] = {60, 58, 50, 255};
    tileColor[13] = {55, 45, 35, 255};
    tileColor[14] = {45, 35, 25, 255};
    tileColor[15] = {35, 25, 15, 255};
    tileColor[16] = {25, 15, 5, 255};
}

void Game2048::Put2OnRandomPos(int currGrid[4][4]) {
    std::vector<std::pair<int, int>> emptyTiles;

    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            if(currGrid[i][j] == 0)
                emptyTiles.push_back(std::make_pair(i, j));
        }
    }

    int rndPos = GetRandomValue(0, emptyTiles.size() - 1);
    currGrid[emptyTiles[rndPos].first][emptyTiles[rndPos].second] = 1;
}

std::vector<int> Game2048::Reduce(std::vector<int> v) {
    std::vector<int> reduced;
    int len = v.size();

    for(int i = 0; i < len; i++) {
        if(i == len - 1) {
            reduced.push_back(v[i]);
            continue;
        }

        if(v[i] == v[i + 1]) {
            reduced.push_back(v[i] + 1);
            i++;
        } else
            reduced.push_back(v[i]);
    }

    return reduced;
}

void Game2048::UpdateUp(int currGrid[4][4], int newGrid[4][4]) {
    std::vector<int> v;
    for(int j = 0; j < 4; j++) {
        v.clear();

        for(int i = 0; i < 4; i++) {
            if(currGrid[i][j] != 0)
                v.push_back(currGrid[i][j]);
            newGrid[i][j] = 0;
        }

        v = Reduce(v);

        for(int i = 0, vi = 0; vi < v.size(); i++, vi++)
            newGrid[i][j] = v[vi];
    }
}

void Game2048::UpdateDown(int currGrid[4][4], int newGrid[4][4]) {
    std::vector<int> v;
    for(int j = 0; j < 4; j++) {
        v.clear();

        for(int i = 3; i >= 0; i--) {
            if(currGrid[i][j] != 0)
                v.push_back(currGrid[i][j]);
            newGrid[i][j] = 0;
        }

        v = Reduce(v);

        for(int i = 3, vi = 0; vi < v.size(); i--, vi++)
            newGrid[i][j] = v[vi];
    }
}

void Game2048::UpdateLeft(int currGrid[4][4], int newGrid[4][4]) {
    std::vector<int> v;
    for(int i = 0; i < 4; i++) {
        v.clear();

        for(int j = 0; j < 4; j++) {
            if(currGrid[i][j] != 0)
                v.push_back(currGrid[i][j]);
            newGrid[i][j] = 0;
        }

        v = Reduce(v);

        for(int j = 0, vi = 0; vi < v.size(); j++, vi++)
            newGrid[i][j] = v[vi];
    }
}

void Game2048::UpdateRight(int currGrid[4][4], int newGrid[4][4]) {
    std::vector<int> v;
    for(int i = 0; i < 4; i++) {
        v.clear();

        for(int j = 3; j >= 0; j--) {
            if(currGrid[i][j] != 0)
                v.push_back(currGrid[i][j]);
            newGrid[i][j] = 0;
        }

        v = Reduce(v);

        for(int j = 3, vi = 0; vi < v.size(); j--, vi++)
            newGrid[i][j] = v[vi];
    }
}

void Game2048::Update() {
    if(!IsKeyDown(KEY_UP))
        activeUp = true;
    if(!IsKeyDown(KEY_DOWN))
        activeDown = true;
    if(!IsKeyDown(KEY_LEFT))
        activeLeft = true;
    if(!IsKeyDown(KEY_RIGHT))
        activeRight = true;

    int newGrid[4][4];

    if(IsKeyDown(KEY_UP) && activeUp) {
        UpdateUp(grid, newGrid);
        activeUp = false;
    } else if(IsKeyDown(KEY_DOWN) && activeDown) {
        UpdateDown(grid, newGrid);
        activeDown = false;
    } else if(IsKeyDown(KEY_LEFT) && activeLeft) {
        UpdateLeft(grid, newGrid);
        activeLeft = false;
    } else if(IsKeyDown(KEY_RIGHT) && activeRight) {
        UpdateRight(grid, newGrid);
        activeRight = false;
    } else
        return;

    bool changed = false;

    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            if(grid[i][j] != newGrid[i][j])
                changed = true;
        }
    }

    if(!changed)
        return;

    availableUndo = true;

    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++)
            last[i][j] = grid[i][j];
    }

    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++)
            grid[i][j] = newGrid[i][j];
    }

    Put2OnRandomPos(grid);
}

void Game2048::DrawTile(float midX, float midY, float tileDim, float fontSize, const char* text, int valTile) {
    DrawRectangle(midX - tileDim / 2.0, midY - tileDim / 2.0, tileDim, tileDim, tileColor[valTile]);

    if(valTile != 0)
        DrawText(text, midX - MeasureText(text, fontSize) / 2.0, midY - fontSize / 2.0, fontSize, BLACK);
}

void Game2048::Draw() {
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            DrawTile(j * len / 4 + len / 8, i * len / 4 + len / 8, len / 4, 60, TextFormat("%i", (1 << grid[i][j])), grid[i][j]);
        }
    }

    DrawLine(0, len / 4, len, len / 4, BLACK);
    DrawLine(0, 2 * len / 4, len, 2 * len / 4, BLACK);
    DrawLine(0, 3 * len / 4, len, 3 * len / 4, BLACK);
    DrawLine(len / 4, 0, len / 4, len, BLACK);
    DrawLine(2 * len / 4, 0, 2 * len / 4, len, BLACK);
    DrawLine(3 * len / 4, 0, 3 * len / 4, len, BLACK);
}

bool Game2048::GetUndo() {
    return availableUndo;
}

void Game2048::Undo() {
    if(!availableUndo)
        return;

    availableUndo = false;
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            grid[i][j] = last[i][j];
        }
    }
}

bool Game2048::checkLose() {
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            if(grid[i][j] == 0)
                return false;
        }
    }

    for(int i = 1; i <= 2; i++) {
        for(int j = 0; j < 4; j++) {
            if(grid[i][j] == grid[i - 1][j] || grid[i][j] == grid[i + 1][j])
                return false;
        }
    }

    for(int i = 0; i < 4; i++) {
        for(int j = 1; j <= 2; j++) {
            if(grid[i][j] == grid[i][j - 1] || grid[i][j] == grid[i][j + 1])
                return false;
        }
    }

    return true;
}

bool Game2048::checkWin() {
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            if(grid[i][j] == target)
                return true;
        }
    }
    return false;
}

void Game2048::continueGame() {
    target++;
}