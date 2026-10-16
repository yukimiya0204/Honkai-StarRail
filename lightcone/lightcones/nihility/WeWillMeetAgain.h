#pragma once

#include "..\..\LightCone.h"
#include "../../../common/tables/lightConeStatusTables/nihility/weWillMeetAgainTables/WeWillMeetAgainTables.h"

class WeWillMeetAgain : public LightCone {
public:
    WeWillMeetAgain(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
private:
    
    WeWillMeetAgainTables mTable;
    void applyAdditionalDmg(Character* character, BattleContext& ctx, std::vector<Enemy*>& enemies);
};