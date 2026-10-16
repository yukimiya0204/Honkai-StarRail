#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/abundance/warmthShortensColdNightsTables/WarmthShortensColdNightsTables.h"
class WarmthShortensColdNights : public LightCone {
public:
    WarmthShortensColdNights(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onBasicAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    WarmthShortensColdNightsTables mTable;void  healMember(BattleContext& ctx);
};