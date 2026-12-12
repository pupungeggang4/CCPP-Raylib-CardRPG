#ifndef UI_H
#define UI_H

#include "includes.h"
#include "types.h"

struct UITitle {
    Vector2 textTitle;
    Rectangle buttonStart;
    Vector2 textStart;
    Rectangle buttonQuit;
    Vector2 textQuit;
};

struct UIFile {
    Vector2 textTitle;
    Rectangle buttonBack;
    Rectangle buttonFile[3];
    Rectangle buttonDelete;
};

struct UIField {
    Rectangle buttonMenu;
    Rectangle buttonInventory;
    Vector2 textInventory;
    Rectangle buttonInteract;
    Vector2 textInteract;
    Rectangle buttonMap;
    Vector2 textMap;
    Rectangle buttonLeft;
    Rectangle buttonRight;
    Rectangle buttonUp;
    Rectangle buttonDown;
};

struct UIInventory {
    Rectangle rect;
    Rectangle buttonClose;
};

struct UIMap {
    Rectangle rect;
    Rectangle buttonClose;
};

struct UIWindowSave {
    Rectangle rect;
    Vector2 textTitle;
    Rectangle buttonYes;
    Vector2 textYes;
    Rectangle buttonNo;
    Vector2 textNo;
};

struct UIBattle {
    Rectangle buttonMenu;
    Rectangle buttonClose;
};

struct UIMenuField {
    Rectangle rect;
    Vector2 textPaused;
    Rectangle buttonResume;
    Vector2 textResume;
    Rectangle buttonExit;
    Vector2 textExit;
    Rectangle buttonQuit;
    Vector2 textQuit;
};

struct UIMenuBattle {
    Rectangle rect;
    Vector2 textPaused;
    Rectangle buttonResume;
    Vector2 textResume;
    Rectangle buttonSurrender;
    Vector2 textSurrender;
    Rectangle buttonExit;
    Vector2 textExit;
    Rectangle buttonQuit;
    Vector2 textQuit;
};

extern UITitle uiTitle;
extern UIField uiField;
extern UIFile uiFile;
extern UIBattle uiBattle;
extern UIInventory uiInventory;
extern UIMap uiMap;
extern UIWindowSave uiWindowSave;
extern UIBattle uiBattle;
extern UIMenuField uiMenuField;
extern UIMenuBattle uiMenuBattle;

#endif
