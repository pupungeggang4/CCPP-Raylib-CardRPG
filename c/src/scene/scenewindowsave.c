#include "scene.h"
#include "asset.h"
#include "ui.h"
#include "render.h"

#include "save.h"
#include "gamevar.h"

void sceneWindowSaveRender(GameVar* gameVar) {
    drawRect(uiWindowSave.rect, YELLOW);
    drawText("Save?", uiWindowSave.textTitle, 20, BLACK);
    drawRect(uiWindowSave.buttonYes, PINK);
    drawText("Yes [Y]", uiWindowSave.textYes, 20, BLACK);
    drawRect(uiWindowSave.buttonNo, PINK);
    drawText("No [N]", uiWindowSave.textNo, 20, BLACK);
}

void sceneWindowSaveKeyDown(GameVar* gameVar) {
    if (IsKeyPressed(KEY_Y)) {
        gameVar->state = ST_NORMAL;
        saveCopy(gameVar, gameVar->selectedSave);
        saveWrite(gameVar);
    } else if (IsKeyPressed(KEY_N)) {
        gameVar->state = ST_NORMAL;
    }
}

void sceneWindowSaveMouseUp(GameVar* gameVar, Vector2 pos, int button) {
    if (CheckCollisionPointRec(pos, uiWindowSave.buttonYes)) {
        gameVar->state = ST_NORMAL;
        saveCopy(gameVar, gameVar->selectedSave);
        saveWrite(gameVar);
    } else if (CheckCollisionPointRec(pos, uiWindowSave.buttonNo)) {
        gameVar->state = ST_NORMAL;
    }
}
