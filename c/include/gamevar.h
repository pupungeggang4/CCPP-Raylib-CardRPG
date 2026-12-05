#ifndef GAMEVAR_H
#define GAMEVAR_H

#include "includes.h"
#include "types.h"
#include "field.h"

struct SceneTitleVar {
    int selected;
};

struct SceneFileVar {
    int selected;
};

struct SceneFieldVar {
    int selected;
    int selectedMenu;
};

struct SceneBattleVar {
    int selected;
};

struct GameVar {
    int running; int width; int height; float aspRatio;
    float dt;
    int scene; int state; int menu; int sceneNext;
    Camera2D camera;

    int keyPressed[4]; 

    SceneTitleVar sceneTitleVar;
    SceneFileVar sceneFileVar;
    SceneFieldVar sceneFieldVar;
    SceneBattleVar sceneBattleVar;

    Field field;
};

extern GameVar gameVar;

#endif
