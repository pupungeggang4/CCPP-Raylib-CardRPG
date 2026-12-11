#ifndef TYPES_H
#define TYPES_H

enum Boolean {FALSE, TRUE};
enum Direction {LEFT, RIGHT, UP, DOWN};

enum TextureName {
    T_MENU, T_MAP, T_INVENTORY, T_INTERACT, T_ARROW_LEFT, T_ARROW_RIGHT, T_ARROW_UP, T_ARROW_DOWN,
    T_ENTITY, T_PLAYER
};

enum EntityType {E_PORTAL = 1, E_SAVE, E_MONSTER};

enum Element {EL_FIRE, EL_WATER, EL_WIND, EL_EARTH, EL_LIGHT, EL_DARK, EL_GRASS, EL_NORMAL};
enum SeqType {SE_DMG, SE_HEAL, SE_SUMMON};

enum SceneName {S_TITLE, S_FILE, S_FIELD, S_BATTLE};
enum SceneStateName {ST_NORMAL, ST_INVENTORY, ST_MAP, ST_SAVE};

typedef struct Asset Asset;

typedef struct UITitle UITitle;
typedef struct UIField UIField;
typedef struct UIFile UIFile;
typedef struct UIInventory UIInventory;
typedef struct UIMap UIMap;
typedef struct UIWindowSave UIWindowSave;
typedef struct UIBattle UIBattle;
typedef struct UIMenuField UIMenuField;
typedef struct UIMenuBattle UIMenuBattle;

typedef struct Vector2i Vector2i;
typedef struct Recti Recti;

typedef struct FieldEntity FieldEntity;
typedef struct FieldPlayer FieldPlayer;
typedef struct Field Field;

typedef struct Seq Seq;
typedef struct Effect Effect;
typedef struct Crystal Crystal;
typedef struct Card Card;
typedef struct Unit Unit;
typedef struct BattlePlayer BattlePlayer;
typedef struct Battle Battle;

typedef struct SceneTitleVar SceneTitleVar;
typedef struct SceneFileVar SceneFileVar;
typedef struct SceneFieldVar SceneFieldVar;
typedef struct SceneBattleVar SceneBattleVar;
typedef struct SaveData SaveData;
typedef struct GameVar GameVar;

#endif
