#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/destruction/woofWalkTimeTables/WoofWalkTimeTables.h"
class WoofWalkTime : public Lightcone {
public:
    WoofWalkTime(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onDoT(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onDoTEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    WoofWalkTimeTables mTable;BuffEntry dmgAllBuff;
    bool isDmgBuffActive;
};