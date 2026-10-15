#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/erudition/theBirthOfTheSelfTables/TheBirthOfTheSelfTables.h"
class TheBirthOfTheSelf : public LightCone {
public:
    TheBirthOfTheSelf(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerInspectEnemy(BattleContext& ctx, Enemy* enemy) override;
    void onWarmerInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) override;
private:
    
    TheBirthOfTheSelfTables mTable;bool isActivated;
};