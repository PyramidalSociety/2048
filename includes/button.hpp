#pragma once

#include <raylib.h>

class Button {
protected:
    Texture2D texture;
    Vector2 pos;
    float width, heigth;
public:
    Button(const char* pathToTexture, float midX, float midY, int width, int height);
    ~Button();

    void Draw();
    bool IsClicked();
};

class UndoButton : public Button {
private:
    Texture2D grayTexture;
public:
    UndoButton(const char* pathToTexture, const char* pathToGrayTexture, float midX, float midY, int width, int height);
    ~UndoButton();

    void Draw(bool availableUndo);
};