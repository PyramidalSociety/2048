#include <raylib.h>
#include "../includes/button.hpp"

Button::Button(const char* pathToTexture, float midX, float midY, int width, int height) {
    Image TextureImg = LoadImage(pathToTexture);

    ImageResize(&TextureImg, width, height);
    texture = LoadTextureFromImage(TextureImg);
    UnloadImage(TextureImg);

    pos.x = midX - width / 2.0;
    pos.y = midY - height / 2.0;
    this->width = width;
    this->heigth = height;
}

Button::~Button() {
    UnloadTexture(texture);
}

void Button::Draw() {
    DrawTextureV(texture, pos, WHITE);
}

bool Button::IsClicked() {
    Rectangle rec = {pos.x, pos.y, width, heigth};

    return (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), rec));
}