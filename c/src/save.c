#include "shape.h"
#include "save.h"
#include "gamevar.h"
#include "field.h"

void saveInit(GameVar* gameVar) {
    char fileList[3][32] = {"save/save1.dat", "save/save2.dat", "save/save3.dat"};
    for (int i = 0; i < 3; i++) {
        FILE *fp = fopen(fileList[i], "r");
        if (!fp) {
            fp = fopen(fileList[i], "w");
            fprintf(fp, "0\n");
            fclose(fp);
        } else {
            fclose(fp);
        }
    }
}

void saveRead(GameVar* gameVar) {
    char fileList[3][32] = {"save/save1.dat", "save/save2.dat", "save/save3.dat"};
    for (int i = 0; i < 3; i++) {
        SaveData* save = &gameVar->saveData[i];
        FILE *fp = fopen(fileList[i], "r");
        fscanf(fp, "%d", &save->valid);
        if (save->valid) {
            fscanf(fp, "%d %d", &save->posCell.x, &save->posCell.y);
        } else {
            fclose(fp);
            continue;
        }
        fclose(fp);
    }
}

void saveLoad(GameVar* gameVar, int index) {
    FieldPlayer* player = &gameVar->field.player;
    SaveData* save = &gameVar->saveData[index];
    if (!save->valid) {
        save->valid = TRUE;
        save->posCell.x = 0; save->posCell.y = 0;
    }
    player->posCell.x = save->posCell.x; player->posCell.y = save->posCell.y;
    player->pos.x = player->posCell.x * 40; player->pos.y = player->posCell.y * 40;
}

void saveDelete(GameVar* gameVar, int index) {
    SaveData* save = &gameVar->saveData[index];
    save->valid = FALSE;
    saveWrite(gameVar);
}

void saveWrite(GameVar* gameVar) {
    char fileList[3][32] = {"save/save1.dat", "save/save2.dat", "save/save3.dat"};
    for (int i = 0; i < 3; i++) {
        SaveData* save = &gameVar->saveData[i];
        FILE *fp = fopen(fileList[i], "w");
        fprintf(fp, "%d\n", save->valid);
        if (save->valid) {
            fprintf(fp, "%d %d\n", save->posCell.x, save->posCell.y);
        } else {
            fclose(fp);
            continue;
        }
        fclose(fp);
    }
}

void saveCopy(GameVar* gameVar, int index) {
    FieldPlayer* player = &gameVar->field.player;
    SaveData* save = &gameVar->saveData[index];

    save->posCell.x = player->posCell.x; save->posCell.y = player->posCell.y;
}
