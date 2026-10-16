#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/destruction/collapsingSkyTables/CollapsingSkyTables.h"
class CollapsingSky : public LightCone {
public:
    CollapsingSky(int rank);

    // 通常攻撃・スキルの与ダメージをブースト
    void onEquip(BattleContext& ctx, CharacterID characterId)    override;

private:

    CollapsingSkyTables mTable;
};
