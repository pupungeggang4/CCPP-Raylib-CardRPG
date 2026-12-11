#ifndef FIELDHANDLER_H
#define FIELDHANDLER_H

#include "includes.h"
#include "types.h"
#include "shape.h"

void fieldEntityInit(GameVar*, FieldEntity*, Vector2i, int);
void fieldEntityUpdate(GameVar*, Field*, FieldEntity*);
void fieldEntityRender(GameVar*, Field*, FieldEntity*);

void playerInit(GameVar*, Field*);
void playerUpdate(GameVar*, Field*);
void playerMove(GameVar*, Field*);
void playerInteract(GameVar*, Field*);
void playerRender(GameVar*, Field*);
int playerCollisionCheck(GameVar*, Field*, Vector2i);

void fieldInit(GameVar*, Field*);
void fieldLoad(GameVar*, Field*);
void fieldUpdate(GameVar*, Field*);
void fieldRender(GameVar*, Field*);

#endif
