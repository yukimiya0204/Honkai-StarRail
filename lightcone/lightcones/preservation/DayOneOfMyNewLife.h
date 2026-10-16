#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/preservation/dayOneOfMyNewLifeTables/DayOneOfMyNewLifeTables.h"
class DayOneOfMyNewLife : public LightCone {
public:
    DayOneOfMyNewLife(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    DayOneOfMyNewLifeTables mTable;
};