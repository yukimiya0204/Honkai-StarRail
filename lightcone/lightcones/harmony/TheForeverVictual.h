#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/harmony/theForeverVictualTables/TheForeverVictualTables.h"
class TheForeverVictual : public LightCone {
public:
    TheForeverVictual(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    TheForeverVictualTables mTable;
};