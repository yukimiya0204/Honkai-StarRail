#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/preservation/amberTables/AmberTables.h"
class Amber : public Lightcone {
public:
    Amber(int rank);

    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;

private:
    
    AmberTables mTable;void updateLowHpBoost(BattleContext& ctx);

    bool lowHpBoostActive;
};
