#include "game.h"
#include "gamevar.h"

#include "asset.h"

#include "save.h"
#include "field.h"
#include "fieldhandler.h"
#include "scene.h"

void gameInit(GameVar* gameVar) {
    gameVar->width = 800; gameVar->height = 600; gameVar->aspRatio = 0.75;
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(gameVar->width, gameVar->height, "Card RPG");
    #ifndef __APPLE__
    int mWidth = GetMonitorWidth(0); int mHeight = GetMonitorHeight(0);
    int wWidth, wHeight;
    if (mWidth * gameVar->aspRatio > mHeight) {
        wHeight = (int)(mHeight * 0.8); wWidth = (int)(wHeight / gameVar->aspRatio);
    } else {
        wWidth = (int)(mWidth * 0.8); wHeight = (int)(wWidth * gameVar->aspRatio);
    }
    SetWindowSize(wWidth, wHeight);
    SetWindowPosition((mWidth - wWidth) / 2, (mHeight - wHeight) / 2);
    #endif
    SetExitKey(KEY_NULL);
    gameVar->running = TRUE;
    Camera2D tempCamera = {0}; gameVar->camera = tempCamera;

    assetLoad(&asset);
    saveInit(gameVar);
    saveRead(gameVar);

    fieldInit(gameVar, &gameVar->field);
    gameVar->scene = S_TITLE;
}

void gameLoop(GameVar* gameVar) {
    gameVar->camera.zoom = (float)(GetRenderWidth()) / gameVar->width;
    gameVar->dt = GetFrameTime();
    gameInputHandle(gameVar);

    sceneUpdates[gameVar->scene](gameVar);
    BeginDrawing();
    ClearBackground(RAYWHITE);
    BeginMode2D(gameVar->camera);
    sceneRenders[gameVar->scene](gameVar);
    EndMode2D();
    EndDrawing();

    if (gameVar->sceneNext != -1) {
        gameVar->scene = gameVar->sceneNext;
        sceneReadys[gameVar->scene](gameVar);
        gameVar->sceneNext = -1;
    }
    if (WindowShouldClose()) gameVar->running = FALSE;
}

void gameInputHandle(GameVar* gameVar) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 pos = Vector2Scale(GetMousePosition(), 1 / gameVar->camera.zoom);
        printf("(%.0f, %.0f)\n", pos.x, pos.y);
        sceneMouseUps[gameVar->scene](gameVar, pos, LEFT);
        gameVar->mouseDown = TRUE;
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) gameVar->mouseDown = FALSE;
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        Vector2 pos = Vector2Scale(GetMousePosition(), 1 / gameVar->camera.zoom);
        printf("(%.0f, %.0f)\n", pos.x, pos.y);
        sceneMouseUps[gameVar->scene](gameVar, pos, RIGHT);
    }

    if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) gameVar->keyPressed[LEFT] = TRUE;
    if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) gameVar->keyPressed[RIGHT] = TRUE;
    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) gameVar->keyPressed[UP] = TRUE;
    if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) gameVar->keyPressed[DOWN] = TRUE;
    if (IsKeyReleased(KEY_A) || IsKeyReleased(KEY_LEFT)) gameVar->keyPressed[LEFT] = FALSE;
    if (IsKeyReleased(KEY_D) || IsKeyReleased(KEY_RIGHT)) gameVar->keyPressed[RIGHT] = FALSE;
    if (IsKeyReleased(KEY_W) || IsKeyReleased(KEY_UP)) gameVar->keyPressed[UP] = FALSE;
    if (IsKeyReleased(KEY_S) || IsKeyReleased(KEY_DOWN)) gameVar->keyPressed[DOWN] = FALSE;

    sceneKeyDowns[gameVar->scene](gameVar);
}

void gameEnd() {
    assetDispose(&asset);
    CloseWindow();
}
