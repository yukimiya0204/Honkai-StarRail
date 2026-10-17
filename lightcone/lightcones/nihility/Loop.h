#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../clightconeameters/lightconeParameters/nihility/loopTables/LoopTables.h"
class Loop : public LightCone {
public:
    Loop(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* target, CharacterID characterId) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* target, CharacterID characterId) override;
private:
    
    LoopTables mTable;bool InspectBoosted;
    BuffEntry buff;
};
