#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/preservation/destinysThreadsForewovenTables/DestinysThreadsForewovenTables.h"
class DestinysThreadsForewoven : public Lightcone {
public:
    DestinysThreadsForewoven(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:

    DestinysThreadsForewovenTables mTable;
};