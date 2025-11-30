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
    tileColor[0] = {29, 29, 29, 255};
    tileColor[1] = {36, 36, 36, 255};
    tileColor[2] = {43, 43, 43, 255};
    tileColor[3] = {51, 51, 51, 255};
    tileColor[4] = {13, 64, 5, 255};
    tileColor[5] = {22, 96, 10, 255};
    tileColor[6] = {27, 128, 15, 255};
    tileColor[7] = {32, 153, 20, 255};
    tileColor[8] = {39, 179, 27, 255};
    tileColor[9] = {45, 208, 33, 255};
    tileColor[10] = {53, 230, 41, 255};
    tileColor[11] = {57, 255, 20, 255};
    tileColor[12] = {96, 255, 71, 255};
    tileColor[13] = {128, 255, 104, 255};
    tileColor[14] = {160, 255, 136, 255};
    tileColor[15] = {192, 255, 170, 255};
    tileColor[16] = {224, 255, 203, 255};

    tileFontColor[0] = {119, 119, 119, 255};
    tileFontColor[1] = {153, 153, 153, 255};
    tileFontColor[2] = {170, 170, 170, 255};
    tileFontColor[3] = {187, 187, 187, 255};
    tileFontColor[4] = {224, 224, 224, 255};
    tileFontColor[5] = {224, 224, 224, 255};
    tileFontColor[6] = {224, 224, 224, 255};
    tileFontColor[7] = {224, 224, 224, 255};
    tileFontColor[8] = {224, 224, 224, 255};
    tileFontColor[9] = {224, 224, 224, 255};
    tileFontColor[10] = {18, 18, 18, 255};
    tileFontColor[11] = {18, 18, 18, 255};
    tileFontColor[12] = {18, 18, 18, 255};
    tileFontColor[13] = {18, 18, 18, 255};
    tileFontColor[14] = {18, 18, 18, 255};
    tileFontColor[15] = {18, 18, 18, 255};
    tileFontColor[16] = {18, 18, 18, 255};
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

bool Game2048::verifyChanged(int newGrid[4][4]) {
    bool changed = false;

    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            if(grid[i][j] != newGrid[i][j])
                changed = true;
        }
    }

    if(!changed)
        return 0;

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

    return 1;
}

void Game2048::UpdateUp(int currGrid[4][4]) {
    int newGrid[4][4];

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

    bool changed = verifyChanged(newGrid);

    if(!changed)
        return;

    animTimer = defaultAnim;

    lastScore = score;

    for(int j = 0; j < 4; j++) {
        int iNew = 0;
        bool taken = false;
        for(int i = 0; i < 4; i++) {
            if(last[i][j] == 0)
                continue;
            nextPos[i][j] = {1.0f * iNew, 1.0f * j};
            if(last[i][j] + 1 == grid[iNew][j] && !taken) {
                taken = 1;
                score += (1 << grid[iNew][j]);
            } else {
                taken = 0;
                iNew++;
            }
        }
    }
}

void Game2048::UpdateDown(int currGrid[4][4]) {
    int newGrid[4][4];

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

    bool changed = verifyChanged(newGrid);

    if(!changed)
        return;

    animTimer = defaultAnim;

    lastScore = score;

    for(int j = 0; j < 4; j++) {
        int iNew = 3;
        bool taken = false;
        for(int i = 3; i >= 0; i--) {
            if(last[i][j] == 0)
                continue;
            nextPos[i][j] = {1.0f * iNew, 1.0f * j};
            if(last[i][j] + 1 == grid[iNew][j] && !taken) {
                taken = 1;
                score += (1 << grid[iNew][j]);
            } else {
                taken = 0;
                iNew--;
            }
        }
    }
}

void Game2048::UpdateLeft(int currGrid[4][4]) {
    int newGrid[4][4];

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

    bool changed = verifyChanged(newGrid);

    if(!changed)
        return;

    animTimer = defaultAnim;

    lastScore = score;

    for(int i = 0; i < 4; i++) {
        int jNew = 0;
        bool taken = false;
        for(int j = 0; j < 4; j++) {
            if(last[i][j] == 0)
                continue;
            nextPos[i][j] = {1.0f * i, 1.0f * jNew};
            if(last[i][j] + 1 == grid[i][jNew] && !taken) {
                taken = 1;
                score += (1 << grid[i][jNew]);
            } else {
                taken = 0;
                jNew++;
            }
        }
    }
}

void Game2048::UpdateRight(int currGrid[4][4]) {
    int newGrid[4][4];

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

    bool changed = verifyChanged(newGrid);

    if(!changed)
        return;

    animTimer = defaultAnim;

    lastScore = score;

    for(int i = 0; i < 4; i++) {
        int jNew = 3;
        bool taken = false;
        for(int j = 3; j >= 0; j--) {
            if(last[i][j] == 0)
                continue;
            nextPos[i][j] = {1.0f * i, 1.0f * jNew};
            if(last[i][j] + 1 == grid[i][jNew] && !taken) {
                taken = 1;
                score += (1 << grid[i][jNew]);
            } else {
                taken = 0;
                jNew--;
            }
        }
    }
}

void Game2048::Update() {
    if(IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
        UpdateUp(grid);
    else if(IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
        UpdateDown(grid);
    else if(IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
        UpdateLeft(grid);
    else if(IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
        UpdateRight(grid);
    else
        return;
}

void Game2048::DrawTile(float midX, float midY, float tileDim, float fontSize, const char* text, int valTile) {
    DrawRectangleRounded(Rectangle{midX - tileDim / 2.0f + tileDim / 40.0f, midY - tileDim / 2.0f + tileDim / 40.0f, tileDim - tileDim / 20.0f, tileDim - tileDim / 20.0f}, 0.15, 0, tileColor[valTile]);

    if(valTile != 0)
        DrawText(text, midX - MeasureText(text, fontSize) / 2.0, midY - fontSize / 2.0, fontSize, tileFontColor[valTile]);
}

void Game2048::Draw() {
    if(animTimer > 0) {
        for(int i = 0; i < 4; i++) {
            for(int j = 0; j < 4; j++) {
                DrawTile(j * len / 4 + len / 8, i * len / 4 + len / 8, len / 4, 60, TextFormat("%i", (1 << last[i][j])), 0);
            }
        }
    }

    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            if(animTimer <= 0) {
                animTimer = 0;
                DrawTile(j * len / 4 + len / 8, i * len / 4 + len / 8, len / 4, 60, TextFormat("%i", (1 << grid[i][j])), grid[i][j]);
                continue;
            }
            if(last[i][j] == 0)
                continue;
            float lastMidX = j * len / 4 + len / 8, lastMidY = i * len / 4 + len / 8;
            float newMidX = nextPos[i][j].y * len / 4 + len / 8, newMidY = nextPos[i][j].x * len / 4 + len / 8;
            float distX = newMidX - lastMidX, distY = newMidY - lastMidY;
            distX *= (animTimer * (1.0f / defaultAnim));
            distY *= (animTimer * (1.0f / defaultAnim));
            DrawTile(newMidX - distX, newMidY - distY, len / 4, 60, TextFormat("%i", (1 << last[i][j])), last[i][j]);
        }
    }
}

void Game2048::UpdateAnim(float frameTime) {
    animTimer -= frameTime;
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

    score = lastScore;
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

int Game2048::getScore() {
    return score;
}