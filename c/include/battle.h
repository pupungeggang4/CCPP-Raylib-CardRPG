#ifndef BATTLE_H
#define BATTLE_H

#include "includes.h"
#include "types.h"

struct Seq {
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


};

struct Card {
    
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
    BattlePlayer player[2];
};

#endif
