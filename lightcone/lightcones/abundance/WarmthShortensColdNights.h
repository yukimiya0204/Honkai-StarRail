#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/abundance/warmthShortensColdNightsTables/WarmthShortensColdNightsTables.h"
class WarmthShortensColdNights : public Lightcone {
public:
    WarmthShortensColdNights(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    WarmthShortensColdNightsTables mTable;void  healMember(BattleContext& ctx);
};