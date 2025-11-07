#include <raylib.h>
#include "../includes/button.hpp"

Button::Button(const char* pathToTexture, float midX, float midY, int width, int height) {
    Image TextureImg = LoadImage(pathToTexture);

    ImageResize(&Image, width, height);
    texture = LoadTextureFromImage(TextureImg);
    UnloadImage(TextureImg);

    pos.x = midX - width / 2.0;
    pos.y = midY - height / 2.0;
}

Button::~Button() {
    UnloadTexture(texture);
}
