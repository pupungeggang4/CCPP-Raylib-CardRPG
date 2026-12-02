#ifndef RENDER_H
#define RENDER_H

#include "includes.h"
#include "types.h"

void drawText(const char*, Vector2, int, Color);
void drawRect(Rectangle, Color);
void drawTexture(Texture2D, Rectangle);
void drawTextureClip(Texture2D, int, int, Vector2, Rectangle);

#endif
