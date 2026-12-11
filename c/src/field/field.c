#include "ui.h"
#include "asset.h"

#include "render.h"

#include "field.h"
#include "fieldhandler.h"

#include "gamevar.h"

int direction[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

void fieldEntityInit(GameVar* gameVar, FieldEntity* entity, Vector2i pos, int type) {
    entity->valid = TRUE;
    entity->posCell = pos;
    entity->pos.x = entity->posCell.x * 40;
    entity->pos.y = entity->posCell.y * 40;
    entity->size.x = 40;
    entity->size.y = 40;
    entity->type = type;
}

void fieldEntityUpdate(GameVar* gameVar, Field* field, FieldEntity* entity) {

}

void fieldEntityRender(GameVar* gameVar, Field* field, FieldEntity* entity) {
    Rectangle rect = {
        entity->pos.x - field->camera.x + field->camera.width / 2.0f - 20,
        entity->pos.y - field->camera.y + field->camera.height / 2.0f - 20,
        entity->size.x, entity->size.y
    };
    Vector2 clip = {20, 20};
    drawTextureClip(asset.texture[T_ENTITY], entity->type - 1, 4, clip, rect);
}

void playerInit(GameVar* gameVar, Field* field) {
    FieldPlayer* player = &field->player;
    player->pos.x = 0; player->pos.y = 0;
    player->size.x = 40; player->size.y = 40;
    player->moving = FALSE; player->movedDistance = 0; player->speed = 200.0f;
}

void playerUpdate(GameVar* gameVar, Field* field) {
    playerMove(gameVar, field);
}

void playerMove(GameVar* gameVar, Field* field) {
    FieldPlayer *player = &field->player;
    Rectangle* moveButton[4] = {&uiField.buttonLeft, &uiField.buttonRight, &uiField.buttonUp, &uiField.buttonDown};
    Vector2 mousePos = Vector2Scale(GetMousePosition(), 1 / gameVar->camera.zoom);

    if (player->moving) {
        player->movedDistance += player->speed * gameVar->dt;
        player->pos.x += direction[player->movingDirection][0] * player->speed * gameVar->dt;
        player->pos.y += direction[player->movingDirection][1] * player->speed * gameVar->dt;
        if (player->movedDistance > 40) {
            player->moving = FALSE;
            player->pos.x = player->posCell.x * 40; player->pos.y = player->posCell.y * 40;
        }
    }
    if (!player->moving) {
        int selectedDirection = -1;
        for (int i = 0; i < 4; i++) {
            if (gameVar->keyPressed[i]) {
                player->facing = i;
                // If player can move
                Vector2i dest = {
                    player->posCell.x + direction[i][0],
                    player->posCell.y + direction[i][1]
                };
                if (!playerCollisionCheck(gameVar, field, dest)) {
                    selectedDirection = i;
                    break;
                }
            }
            if (gameVar->mouseDown) {
                if (CheckCollisionPointRec(mousePos, *moveButton[i])) {
                    // If player can move
                    Vector2i dest = {
                        player->posCell.x + direction[i][0],
                        player->posCell.y + direction[i][1]
                    };
                    if (!playerCollisionCheck(gameVar, field, dest)) {
                        selectedDirection = i;
                        break;
                    }
                }
            }
        }
        if (selectedDirection > -1) {
            player->posCell.x += direction[selectedDirection][0]; player->posCell.y += direction[selectedDirection][1];
            player->movingDirection = selectedDirection;
            player->moving = TRUE;
            player->movedDistance = 0;
        }
    }
}

int playerCollisionCheck(GameVar* gameVar, Field* field, Vector2i dest) {
    FieldPlayer *player = &field->player;
    for (int i = 0; i < 128; i++) {
        Recti wall = field->wall[i];
        if (dest.x >= wall.x && dest.x < wall.x + wall.width && dest.y >= wall.y && dest.y < wall.y + wall.height) {
            return TRUE;
        }
    }
    return FALSE;
}

void playerInteract(GameVar* gameVar, Field* field) {
    FieldPlayer *player = &field->player;

    for (int i = 0; i < 128; i++) {
        FieldEntity* monster = &field->monsterList[i];
        if (monster->valid) {
            if (player->posCell.x == monster->posCell.x && player->posCell.y == monster->posCell.y) {
                gameVar->sceneNext = S_BATTLE;
            }
        }
    }

    for (int i = 0; i < 128; i++) {
        FieldEntity* entity = &field->entityList[i];
        if (entity->valid) {
            if (player->posCell.x == entity->posCell.x && player->posCell.y == entity->posCell.y) {
                if (entity->type == E_SAVE) gameVar->state = ST_SAVE;
            }
        }
    }
}

void playerRender(GameVar* gameVar, Field* field) {
    FieldPlayer* player = &field->player;
    Rectangle rect = {
        player->pos.x - field->camera.x + field->camera.width / 2.0f - 20,
        player->pos.y - field->camera.y + field->camera.height / 2.0f - 20,
        player->size.x, player->size.y
    };
    drawRect(rect, BLUE);
}

void fieldLoad(GameVar* gameVar, Field* field) {
    FILE* fp = fopen("data/world.dat", "r");
    if (!fp) {
        printf("Cannot open data!\n");
        gameVar->running = FALSE;
    } else {
        char line[64]; char buf[16];
        int x = 0, y = 0, w = 0, h = 0;
        int eindex = 0, windex = 0, type = 0;
        while (fgets(line, sizeof(line), fp)) {
            if (sscanf(line, "%s", buf) == 1) {
                if (!strcmp(buf, "SAVE")) {
                    type = E_SAVE;
                    if (sscanf(line, "%s %d %d", buf, &x, &y) == 3) {
                        fieldEntityInit(gameVar, &field->entityList[eindex], (Vector2i){x, y}, type);
                        eindex += 1;
                    }
                } else if (!strcmp(buf, "PORTAL")) {
                    type = E_PORTAL;
                    if (sscanf(line, "%s %d %d", buf, &x, &y) == 3) {
                        fieldEntityInit(gameVar, &field->entityList[eindex], (Vector2i){x, y}, type);
                        eindex += 1;
                    }
                } else if (!strcmp(buf, "WALL")) {
                    if (sscanf(line, "%s %d %d %d %d", buf, &x, &y, &w, &h) == 5) {
                        printf("GGANG\n");
                        field->wall[windex].x = x; field->wall[windex].y = y;
                        field->wall[windex].width = w; field->wall[windex].height = h;
                        windex += 1;
                    }
                }
            }
        }
        fclose(fp);
    }
}

void fieldInit(GameVar* gameVar, Field* field) {
    field->camera.x = 0; field->camera.y = 0;
    field->camera.width = 800; field->camera.height = 600;

    playerInit(gameVar, field);
    for (int i = 0; i < 128; i++) {
        FieldEntity entity = {0};
        field->entityList[i] = entity;
        FieldEntity monster = {0};
        field->monsterList[i] = monster;
        Recti wall = {0};
        field->wall[i] = wall;
    }
    fieldLoad(gameVar, field);
}

void fieldUpdate(GameVar* gameVar, Field* field) {
    playerUpdate(gameVar, field);
}

void fieldRender(GameVar* gameVar, Field* field) {
    FieldPlayer* player = &field->player;
    field->camera.x = player->pos.x; field->camera.y = player->pos.y;
    for (int i = 0; i < 128; i++) {
        if (field->entityList[i].valid) {
            fieldEntityRender(gameVar, field, &field->entityList[i]);
        }
        if (field->monsterList[i].valid) {
            fieldEntityRender(gameVar, field, &field->monsterList[i]);
        }
    }
    for (int i = 0; i < 128; i++) {
        Rectangle rect = {
            field->wall[i].x * 40 - field->camera.x + field->camera.width / 2.0f - 20,
            field->wall[i].y * 40 - field->camera.y + field->camera.height / 2.0f - 20,
            field->wall[i].width * 40, field->wall[i].height * 40
        };
        drawRect(rect, GREEN);
    }
    playerRender(gameVar, field);
}
