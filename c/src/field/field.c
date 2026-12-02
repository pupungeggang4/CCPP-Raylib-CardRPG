#include "asset.h"

#include "render.h"

#include "field.h"
#include "fieldhandler.h"

#include "gamevar.h"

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
        entity->pos.x - entity->size.x / 2.0f - field->camera.x + field->camera.width / 2.0f,
        entity->pos.y - entity->size.y / 2.0f - field->camera.y + field->camera.height / 2.0f,
        entity->size.x, entity->size.y
    };
    Vector2 clip = {20, 20};
    drawTextureClip(asset.texture[T_ENTITY], entity->type - 1, 4, clip, rect);
}

void playerInit(GameVar* gameVar, Field* field) {
    FieldPlayer* player = &field->player;
    player->pos.x = 0; player->pos.y = 0;
    player->size.x = 40; player->size.y = 40;
}

void playerUpdate(GameVar* gameVar, Field* field) {

}

void playerRender(GameVar* gameVar, Field* field) {
    FieldPlayer* player = &field->player;
    Rectangle rect = {
        player->pos.x - player->size.x / 2.0f - field->camera.x + field->camera.width / 2.0f,
        player->pos.y - player->size.y / 2.0f - field->camera.y + field->camera.height / 2.0f,
        player->size.x, player->size.y
    };
    drawRect(rect, BLUE);
}

void fieldInit(GameVar* gameVar, Field* field) {
    field->camera.x = 0; field->camera.y = 0;
    field->camera.width = 800; field->camera.height = 600;

    playerInit(gameVar, field);

    for (int i = 0; i < 128; i++) {
        FieldEntity entity = {0};
        field->entityList[i] = entity;
    }
    fieldEntityInit(gameVar, &field->entityList[0], (Vector2i){-5, 0}, E_PORTAL);
    fieldEntityInit(gameVar, &field->entityList[1], (Vector2i){5, 0}, E_SAVE);
    fieldEntityInit(gameVar, &field->entityList[2], (Vector2i){0, -5}, E_MONSTER);
}

void fieldUpdate(GameVar* gameVar, Field* field) {

}

void fieldRender(GameVar* gameVar, Field* field) {
    for (int i = 0; i < 128; i++) {
        if (field->entityList[i].valid) {
            fieldEntityRender(gameVar, field, &field->entityList[i]);
        }
    }
    playerRender(gameVar, field);
}
