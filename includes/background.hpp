#pragma once

#include <raylib.h>

class Background {
private:
    Texture texture;
public:
    Background(const char* pathToTexture);
    ~Background();

    void Draw();
};