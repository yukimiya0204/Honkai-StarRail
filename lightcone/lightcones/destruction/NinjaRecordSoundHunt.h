#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/destruction/ninjaRecordSoundHuntTables/NinjaRecordSoundHuntTables.h"
class NinjaRecordSoundHunt : public LightCone {
public:
    NinjaRecordSoundHunt(int rank);

    void onEquip(BattleContext& ctx) override;
    void onWarmerHit(BattleContext& ctx, Enemy* enemy) override;
    void onHealEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) override;
    void onMyTurnStart(BattleContext& ctx) override;
private:
    
    NinjaRecordSoundHuntTables mTable;void applyCritDmgBuff(BattleContext& ctx);
    bool available = true;
};