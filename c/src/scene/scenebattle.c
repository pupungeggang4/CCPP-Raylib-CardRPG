#include "scene.h"

#include "asset.h"
#include "ui.h"
#include "render.h"

#include "gamevar.h"

void sceneBattleReady(GameVar* gameVar) {

}

void sceneBattleUpdate(GameVar* gameVar) {
}

void sceneBattleRender(GameVar* gameVar) {
    drawTexture(asset.texture[T_MENU], uiBattle.buttonMenu);

    if (gameVar->menu) {
        sceneMenuBattleRender(gameVar);
    }
}

void sceneBattleKeyDown(GameVar* gameVar) {
    if (gameVar->menu) {
        if (IsKeyPressed(KEY_ESCAPE)) gameVar->menu = false;
        sceneMenuBattleKeyDown(gameVar);
    } else {
        if (IsKeyPressed(KEY_ESCAPE)) gameVar->menu = true;
    }
}

void sceneBattleMouseUp(GameVar* gameVar, Vector2 pos, int button) {
    if (gameVar->menu) {
        if (CheckCollisionPointRec(pos, uiBattle.buttonMenu)) gameVar->menu = false;
        sceneMenuBattleMouseUp(gameVar, pos, button);
    } else {
        if (CheckCollisionPointRec(pos, uiBattle.buttonMenu)) gameVar->menu = true;
    }
}
