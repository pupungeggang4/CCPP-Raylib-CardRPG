#ifndef BATTLE_H
#define BATTLE_H

#include "includes.h"
#include "types.h"

struct Seq {
    int type;
    int factor[16];
};

struct Effect {
};

struct Crystal {
    int element;
    Effect effect;
};

struct Unit {
    int valid;
    int id; int energy;
    int attack; int hp; int hpMax; int armor;
    int effect[16];
};

struct Card {
    int cost[16];
    int type; int attack; int life;
    Seq sequence;
};

struct BattlePlayer {
    Crystal crystalHand[16];
    Crystal crystalDeck[64];
    Card hand[16];
    Card deck[64];

    int turnEnergy;
    int exEnergy; int exDraw;
    int power; int hardness; int leadership;
};

struct Battle {
    int monsterID;
    BattlePlayer player[2];
};

#endif
