#pragma once

#include <raylib.h>

class Button {
private:
    Texture2D texture;
    Vector2 pos;
public:
    Button(const char* pathToTexture, float midX, float midY, int width, int height);
    ~Button();

    void Draw();
};