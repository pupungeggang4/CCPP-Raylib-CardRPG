#include "game.h"
#include "gamevar.h"

#include "asset.h"

#include "save.h"
#include "field.h"
#include "fieldhandler.h"
#include "scene.h"

void gameInit(GameVar* gameVar) {
    gameVar->width = 800; gameVar->height = 600; gameVar->aspRatio = 0.75;
    gameVar->fullscreen = FALSE;
    gameVar->running = TRUE;
    Camera2D tempCamera = {0}; gameVar->camera = tempCamera;

    #ifndef __APPLE__
    SetConfigFlags(FLAG_WINDOW_HIGHDPI | FLAG_VSYNC_HINT);
    #else
    SetConfigFlags(FLAG_VSYNC_HINT);
    #endif
    InitWindow(gameVar->width, gameVar->height, "Card RPG");
    gameSetMode(gameVar);

    SetExitKey(KEY_F10);

    assetLoad(&asset);
    saveInit(gameVar);

    fieldInit(gameVar, &gameVar->field);
    gameVar->scene = S_TITLE;
}

void gameLoop(GameVar* gameVar) {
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
    if (IsKeyPressed(KEY_F11)) {
        gameVar->fullscreen = 1 - gameVar->fullscreen;
        gameSetMode(gameVar);
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mouse = Vector2Multiply(GetMousePosition(), GetWindowScaleDPI());
        Vector2 pos = GetScreenToWorld2D(mouse, gameVar->camera);
        printf("(%.0f, %.0f)\n", mouse.x, mouse.y);
        sceneMouseUps[gameVar->scene](gameVar, pos, LEFT);
        gameVar->mouseDown = TRUE;
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) gameVar->mouseDown = FALSE;
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        Vector2 mouse = Vector2Multiply(GetMousePosition(), GetWindowScaleDPI());
        Vector2 pos = GetScreenToWorld2D(mouse, gameVar->camera);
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

void gameSetMode(GameVar* gameVar) {
    int width, height;
    int monitor = GetCurrentMonitor();
    int screenWidth = GetMonitorWidth(monitor);
    int screenHeight = GetMonitorHeight(monitor);

    if (gameVar->fullscreen) {
        SetWindowState(FLAG_BORDERLESS_WINDOWED_MODE);
        height = screenHeight;
        width = height / gameVar->aspRatio;
        gameVar->camera.zoom = (float)GetScreenHeight() / gameVar->height;
        printf("%f\n", gameVar->camera.zoom);
        gameVar->camera.offset = (Vector2){
            (screenWidth - width) / 2, (screenHeight - height) / 2
        };    
    } else {
        ClearWindowState(FLAG_BORDERLESS_WINDOWED_MODE);
        gameVar->camera.offset = (Vector2){0, 0};
        gameVar->camera.zoom = (float)GetScreenWidth() / gameVar->width;
    }
}
