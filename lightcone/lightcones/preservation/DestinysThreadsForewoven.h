#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/preservation/destinysThreadsForewovenTables/DestinysThreadsForewovenTables.h"
class DestinysThreadsForewoven : public LightCone {
public:
    DestinysThreadsForewoven(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:

    DestinysThreadsForewovenTables mTable;
};