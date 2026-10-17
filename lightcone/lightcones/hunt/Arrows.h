#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/hunt/arrowsTables/ArrowsTables.h"
class Arrows : public LightCone {
public:
    Arrows(int rank);

    // 戦闘開始時にCRIT率をブースト
    void onEquip(BattleContext& ctx, CharacterID characterId)    override;

private:


    ArrowsTables mTable;
};
