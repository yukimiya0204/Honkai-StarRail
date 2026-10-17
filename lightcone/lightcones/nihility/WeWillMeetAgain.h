#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/nihility/weWillMeetAgainTables/WeWillMeetAgainTables.h"

class WeWillMeetAgain : public lightcone {
public:
    WeWillMeetAgain(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
private:
    
    WeWillMeetAgainTables mTable;
    void applyAdditionalDmg(Character* character, BattleContext& ctx, std::vector<Enemy*>& enemies);
};