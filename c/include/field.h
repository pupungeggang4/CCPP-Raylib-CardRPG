#ifndef FIELD_H
#define FIELD_H

#include "includes.h"
#include "types.h"
#include "shape.h"

struct FieldEntity {
    int type;
    int valid;

    Vector2i posCell;
    Vector2 pos;
    Vector2 size;
};

struct FieldPlayer {
    Vector2i posCell;
    Vector2 pos;
    Vector2 size;

    int moving;
    float speed;
    float movedDistance;
    int movingDirection;
    int facing;
};

struct Field {
    Rectangle camera;
    FieldEntity entityList[128];
    FieldEntity monsterList[128];
    Recti wall[128];
    FieldPlayer player;
};

extern int direction[4][2];

#endif
