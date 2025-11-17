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

    return (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), rec));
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

TextRec::TextRec(const char* text, float midX, float midY, float fontSize, Color COLOR, Color FONTCOLOR) : text(text),
                                                                                                           fontSize(fontSize),
                                                                                                           COLOR(COLOR),
                                                                                                           FONTCOLOR(FONTCOLOR) {
    pos.x = midX - MeasureText(text, fontSize) / 2.0f;
    pos.y = midY - fontSize / 2.0f;
    width = MeasureText(text, fontSize);
    height = fontSize;
}

void TextRec::DrawTxt() {
    DrawText(text, pos.x, pos.y, fontSize, FONTCOLOR);
}

void TextRec::DrawRec() {
    DrawRectangleRounded(Rectangle{pos.x - fontSize / 4.0f, pos.y - fontSize / 4.0f, width + fontSize / 2.0f, height + fontSize / 2.0f}, 0.5, 0, COLOR);
}

void TextRec::Draw() {
    DrawRec();
    DrawTxt();
}

TextButton::TextButton(const char* text, float midX, float midY, float fontSize, Color COLOR, Color HOVERCOLOR, Color FONTCOLOR, Color FONTHOVERCOLOR) : TextRec(text, midX, midY, fontSize, COLOR, FONTCOLOR) {
    this->HOVERCOLOR = HOVERCOLOR;
    this->FONTHOVERCOLOR = FONTHOVERCOLOR;
}

void TextButton::DrawRec() {
    Color currColor;

    if(CheckCollisionPointRec(GetMousePosition(), Rectangle{pos.x - fontSize / 4.0f, pos.y - fontSize / 4.0f, width + fontSize / 2.0f, height + fontSize / 2.0f}))
        currColor = HOVERCOLOR;
    else
        currColor = COLOR;

    DrawRectangleRounded(Rectangle{pos.x - fontSize / 4.0f, pos.y - fontSize / 4.0f, width + fontSize / 2.0f, height + fontSize / 2.0f}, 0.5, 0, currColor);
}

void TextButton::DrawTxt() {
    Color currColor;

    if(CheckCollisionPointRec(GetMousePosition(), Rectangle{pos.x - fontSize / 4.0f, pos.y - fontSize / 4.0f, width + fontSize / 2.0f, height + fontSize / 2.0f}))
        currColor = FONTHOVERCOLOR;
    else
        currColor = FONTCOLOR;

    DrawText(text, pos.x, pos.y, fontSize, currColor);
}

void TextButton::Draw() {
    DrawRec();
    DrawTxt();
}

bool TextButton::IsClicked() {
    Rectangle rec = {pos.x - fontSize / 4.0f, pos.y - fontSize / 4.0f, width + fontSize / 2.0f, height + fontSize / 2.0f};

    return (CheckCollisionPointRec(GetMousePosition(), rec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON));
}

ScoreTxt::ScoreTxt(float midX, float midY, float fontSize, Color COLOR, Color FONTCOLOR) : TextRec("Score:\n0", midX, midY, fontSize, COLOR, FONTCOLOR) {
    mid.x = midX;
    mid.y = midY;
    height *= 2;
}

void ScoreTxt::Draw(int score) {
    text = TextFormat("Score:\n%i", score);
    width = MeasureText(text, fontSize);
    pos.x = mid.x - MeasureText(text, fontSize) / 2.0f;
    DrawRec();

    text = "Score:";
    pos.x = mid.x - MeasureText(text, fontSize) / 2.0f;
    DrawTxt();

    text = TextFormat("%i", score);
    pos.x = mid.x - MeasureText(text, fontSize) / 2.0f;
    pos.y += fontSize;
    DrawTxt();
    pos.y -= fontSize;
}