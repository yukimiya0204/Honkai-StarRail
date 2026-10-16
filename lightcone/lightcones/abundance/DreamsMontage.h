#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/dreamsMontageTables/DreamsMontageTables.h"
class DreamsMontage : public LightCone {
public:
    DreamsMontage(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:    

    DreamsMontageTables mTable;
};