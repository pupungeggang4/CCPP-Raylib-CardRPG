#include "shape.h"
#include "save.h"
#include "gamevar.h"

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
        SaveData* save = gameVar->saveData[i];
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
}

void saveWrite(GameVar* gameVar) {
    char fileList[3][32] = {"save/save1.dat", "save/save2.dat", "save/save3.dat"};
    for (int i = 0; i < 3; i++) {
        SaveData* save = gameVar->saveData[i];
        FILE *fp = fopen(fileList[i], "w");
        fprintf(fp, "%d\n", save->valid);
        if (save->valid) {
            fprintf(fp, "%d %d", save->posCell.x, save->posCell.y);
        } else {
            fclose(fp);
            continue;
        }
        fclose(fp);
    }
}

void saveCopy(GameVar* gameVar, int index) {
}
