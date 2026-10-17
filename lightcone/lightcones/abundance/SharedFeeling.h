#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/sharedFeelingTables/SharedFeelingTables.h"
class SharedFeeling : public LightCone {
public:
    SharedFeeling(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    SharedFeelingTables mTable;
};