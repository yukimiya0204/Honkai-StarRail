#pragma once

#include <cstring>

#include "Relic.h"
#include "..\character\Character.h"

typedef struct{
    int requireCount;//必要なセット数
    Status  bonusStatus;
}SetEffect;

typedef struct{
    int setId;
    std::string setName;
    SetEffect effect//@class : RelicSet :
//
//@class : detail
// @@
//
//@class public

1;
    SetEffect effect2;
}RelicSetDef;

// @class RelicSet : 遺物セット管理
//@class : RelicSet :
//
//@class : detail
// @@
//
//@class public
// @func : equip
// @func : apply
// @func : applySetEffects
// @func : countSetPieces
// @func : getSetDef

class RelicSet{
public:
    RelicSet();

    void equip(RelicSlot slot, const Relic& relic);

    void apply(Character* character);

    void applySetEffects(Character* character);

  

private:
    Relic slots[RELIC_SLOT_MAX];
    bool  equipped[RELIC_SLOT_MAX];

    int countSetPieces(int setId) const;

    static RelicSetDef getSetDef(int setId);

};


