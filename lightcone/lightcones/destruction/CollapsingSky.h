#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/destruction/collapsingSkyTables/CollapsingSkyTables.h"
//@class : CollapsingSky :
//
//@class : detail
// @@
//
//@class public

class CollapsingSky : public Lightcone {
public:
    CollapsingSky(int rank);

    // 通常攻撃・スキルの与ダ//@class : CollapsingSky :
//
//@class : detail
// @@
//
//@class public

メージをブースト
    void onEquip(BattleContext& ctx, CharacterID characterId)    override;

private:

    CollapsingSkyTables mTable;
};
