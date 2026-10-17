#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/destruction/ninjaRecordSoundHuntTables/NinjaRecordSoundHuntTables.h"
class NinjaRecordSoundHunt : public Lightcone {
public:
    NinjaRecordSoundHunt(int rank);

    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onHealEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    NinjaRecordSoundHuntTables mTable;void applyCritDmgBuff(BattleContext& ctx);
    bool available = true;
};