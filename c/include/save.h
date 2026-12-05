#ifndef SAVE_H
#define SAVE_H

#include "includes.h"
#include "types.h"

void saveInit(GameVar*);
void saveRead(GameVar*);
void saveLoad(GameVar*, int);
void saveNew(GameVar*, int);
void saveWrite(GameVar*);
void saveCopy(GameVar*, int);

#endif
