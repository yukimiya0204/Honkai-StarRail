#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/sharedFeelingTables/SharedFeelingTables.h"
class SharedFeeling : public LightCone {
public:
    SharedFeeling(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:

    SharedFeelingTables mTable;
};