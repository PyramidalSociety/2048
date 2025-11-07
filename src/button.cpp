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

UndoButton::UndoButton(const char* pathToTexture, const char* pathToGrayTexture, float midX, float midY, int width, int height) : Button(pathToTexture, midX, midY, width, height) {
    Image grayTextureImg = LoadImage(pathToGrayTexture);

    ImageResize(&grayTextureImg, width, height);
    grayTexture = LoadTextureFromImage(grayTextureImg);
    UnloadImage(grayTextureImg);
}

UndoButton::~UndoButton() {
    UnloadTexture(texture);
    UnloadTexture(grayTexture);
}

void UndoButton::Draw(bool availableUndo) {
    if(availableUndo)
        DrawTextureV(texture, pos, WHITE);
    else
        DrawTextureV(grayTexture, pos, WHITE);
}