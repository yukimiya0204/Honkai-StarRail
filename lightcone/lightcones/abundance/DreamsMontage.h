#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/dreamsMontageTables/DreamsMontageTables.h"
class DreamsMontage : public lightcone {
public:
    DreamsMontage(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:    

    DreamsMontageTables mTable;
};