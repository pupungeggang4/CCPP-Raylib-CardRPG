#include "render.h"

void drawText(const char* text, Vector2 pos, int size, Color color) {
    DrawTextEx(GetFontDefault(), text, pos, size, size / 10.0f, color);
}

void drawRect(Rectangle rect, Color color) {
    DrawRectangleRec(rect, color);
}

void drawTexture(Texture2D texture, Rectangle rect) {
    Vector2 pos = {rect.x, rect.y};
    DrawTextureV(texture, pos, WHITE);
}

void drawTextureClip(Texture2D texture , int index, int col, Vector2 clip, Rectangle rect) {
    int x = index % col;
    int y = (index - x) / col;
    Rectangle src = {
        clip.x * x, clip.y * y, clip.x, clip.y
    };
    Vector2 origin = {0, 0};
    DrawTexturePro(texture, src, rect, origin, 0, WHITE);
}
