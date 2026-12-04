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

    // 通常攻撃・スキルの与ダメージをブースト
    void onEquip(CharacterID characterId)    override;

private:

    CollapsingSkyTables mTable;
};
