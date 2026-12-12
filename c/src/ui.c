#include "ui.h"

UITitle uiTitle = {
    {20, 20}, // textTitle
    {160, 160, 480, 80}, // buttonStart
    {180, 180}, // textStart
    {160, 240, 480, 80}, // buttonQuit
    {180, 260}, // textQuit
};

UIFile uiFile = {
    {20, 20}, // textTitle
    {740, 20, 40, 40}, // buttonBack
    {{40, 80, 240, 400}, {280, 80, 240, 400}, {520, 80, 240, 400}}, // buttonFile
    {680, 500, 80, 80}, // buttonDelete
};

UIField uiField = {
    {740, 20, 40, 40}, // buttonMenu
    {740, 540, 40, 40}, // buttonInventory
    {722, 540}, // textInventory
    {740, 480, 40, 40}, // buttonInteract
    {722, 480}, // textInteract
    {680, 540, 40, 40}, // buttonMap
    {662, 540}, // textMap
    {20, 480, 40, 40}, // buttonLeft
    {140, 480, 40, 40}, // buttonRight
    {80, 420, 40, 40}, // buttonUp
    {80, 540, 40, 40}, // buttonDown
};

UIInventory uiInventory = {
    {80, 40, 640, 520}, // rect
    {680, 40, 40, 40}, // buttonClose
};

UIMap uiMap = {
    {80, 40, 640, 520}, // rect
    {680, 40, 40, 40}, // buttonClose
};

UIWindowSave uiWindowSave = {
    {160, 180, 480, 240}, // rect
    {180, 200}, // textTitle
    {180, 300, 160, 80}, // buttonYes
    {200, 320}, // textYes
    {460, 300, 160, 80}, // buttonNo
    {480, 320}, // textNo
};

UIMenuField uiMenuField = {
    {160, 140, 480, 320}, // rect
    {180, 160}, // textPaused
    {160, 220, 480, 80}, // buttonResume
    {180, 240}, // textResume
    {160, 300, 480, 80}, // buttonExit
    {180, 320}, // textExit
    {160, 380, 480, 80}, // buttonQuit
    {180, 400}, // textQuit
};

UIBattle uiBattle = {
    {740, 20, 40, 40} // buttonMenu
};

UIMenuBattle uiMenuBattle = {
    {160, 100, 480, 400}, // rect
    {180, 120}, // textPaused
    {160, 180, 480, 80}, // buttonResume
    {180, 200}, // textResume
    {160, 260, 480, 80}, // buttonSurrender
    {180, 280}, // textSurrender
    {160, 340, 480, 80}, // buttonExit
    {180, 360}, // textExit
    {160, 420, 480, 80}, // buttonQuit
    {180, 440} // textQuit
};
