#include "scene.h"
#include "asset.h"
#include "ui.h"
#include "render.h"

#include "field.h"
#include "fieldhandler.h"
#include "gamevar.h"

void sceneMapRender(GameVar* gameVar) {
    drawRect(uiMap.rect, YELLOW);
    drawRect(uiMap.buttonClose, RED);
}

void sceneMapMouseUp(GameVar* gameVar, Vector2 pos, int button) {
    if (CheckCollisionPointRec(pos, uiMap.buttonClose)) gameVar->state = ST_NORMAL;
}

void sceneMapKeyDown(GameVar* gameVar) {
    if (IsKeyPressed(KEY_M)) gameVar->state = ST_NORMAL;
}
