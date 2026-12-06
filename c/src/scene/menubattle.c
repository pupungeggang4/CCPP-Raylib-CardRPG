#include "scene.h"

#include "ui.h"
#include "render.h"

#include "gamevar.h"

void sceneMenuBattleRender(GameVar* gameVar) {
    SceneBattleVar* sceneVar = &gameVar->sceneBattleVar;

    drawRect(uiMenuBattle.rect, YELLOW);
    drawRect(uiMenuBattle.buttonResume, YELLOW);
    drawRect(uiMenuBattle.buttonSurrender, YELLOW);
    drawRect(uiMenuBattle.buttonExit, YELLOW);
    drawRect(uiMenuBattle.buttonQuit, YELLOW);

    if (sceneVar->selectedMenu == 0) drawRect(uiMenuBattle.buttonResume, PINK);
    else if (sceneVar->selectedMenu == 1) drawRect(uiMenuBattle.buttonSurrender, PINK);
    else if (sceneVar->selectedMenu == 2) drawRect(uiMenuBattle.buttonExit, PINK);
    else if (sceneVar->selectedMenu == 3) drawRect(uiMenuBattle.buttonQuit, PINK);

    drawText("Paused", uiMenuBattle.textPaused, 20, BLACK);
    drawText("Resume", uiMenuBattle.textResume, 20, BLACK);
    drawText("Surrender", uiMenuBattle.textSurrender, 20, BLACK);
    drawText("Exit Game", uiMenuBattle.textExit, 20, BLACK);
    drawText("Quit Game", uiMenuBattle.textQuit, 20, BLACK);
}

void sceneMenuBattleKeyDown(GameVar* gameVar) {
    SceneBattleVar* sceneVar = &gameVar->sceneBattleVar;
    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) sceneVar->selectedMenu = (sceneVar->selectedMenu + 3) % 4;
    else if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) sceneVar->selectedMenu = (sceneVar->selectedMenu + 1) % 4;
    else if (IsKeyPressed(KEY_ENTER)) {
        if (sceneVar->selectedMenu == 0) gameVar->menu = FALSE;
        else if (sceneVar->selectedMenu == 1) {
            gameVar->menu = FALSE;
            gameVar->sceneNext = S_FIELD;
        } else if (sceneVar->selectedMenu == 2) {
            gameVar->menu = FALSE;
            gameVar->sceneNext = S_TITLE;
        } else if (sceneVar->selectedMenu == 3) {
            gameVar->running = FALSE;
        }
    }
}

void sceneMenuBattleMouseUp(GameVar* gameVar, Vector2 pos, int button) {
    if (CheckCollisionPointRec(pos, uiMenuBattle.buttonResume)) {
        gameVar->menu = FALSE;
    } else if (CheckCollisionPointRec(pos, uiMenuBattle.buttonSurrender)) {
        gameVar->menu = FALSE;
        gameVar->sceneNext = S_FIELD;
    } else if (CheckCollisionPointRec(pos, uiMenuBattle.buttonExit)) {
        gameVar->menu = FALSE;
        gameVar->sceneNext = S_TITLE;
    } else if (CheckCollisionPointRec(pos, uiMenuBattle.buttonQuit)) {
        gameVar->running = FALSE;
    }
}
