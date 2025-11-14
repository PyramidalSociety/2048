#include <raylib.h>
#include "../includes/background.hpp"

Background::Background(const char* pathToTexture) {
    Image bgImg = LoadImage(pathToTexture);
    ImageResize(&bgImg, GetScreenWidth(), GetScreenHeight());

    texture = LoadTextureFromImage(bgImg);

    UnloadImage(bgImg);
}

Background::~Background() {
    UnloadTexture(texture);
}

void Background::Draw() {
    DrawTexture(texture, 0, 0, WHITE);
}