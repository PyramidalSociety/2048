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

class TextRec {
protected:
    void DrawRec();
    void DrawTxt();
    const char* text;
    float fontSize;
    float width, height;
    Color COLOR, FONTCOLOR;
    Vector2 pos;
public:
    TextRec(const char* text, float midX, float midY, float fontSize, Color COLOR, Color FONTCOLOR);
    void Draw();
};

class TextButton : public TextRec {
private:
    Color HOVERCOLOR, FONTHOVERCOLOR;

    void DrawRec();
    void DrawTxt();
public:
    TextButton(const char* text, float midX, float midY, float fontSize, Color COLOR, Color HOVERCOLOR, Color FONTCOLOR, Color FONTHOVERCOLOR);

    void Draw();

    bool IsClicked();
};

class ScoreTxt : public TextRec {
private:
    Vector2 mid;
public:
    ScoreTxt(float midX, float midY, float fontSize, Color COLOR, Color FONTCOLOR);
    void Draw(int score);
};