#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/destruction/collapsingSkyTables/CollapsingSkyTables.h"
class CollapsingSky : public lightcone {
public:
    CollapsingSky(int rank);

    // 通常攻撃・スキルの与ダメージをブースト
    void onEquip(BattleContext& ctx, CharacterID characterId)    override;

private:

    CollapsingSkyTables mTable;
};
