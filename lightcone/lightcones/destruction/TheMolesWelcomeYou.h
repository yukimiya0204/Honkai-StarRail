#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/destruction/theMolesWelcomeYouTables/TheMolesWelcomeYouTables.h"
class TheMolesWelcomeYou : public LightCone {
public:
    TheMolesWelcomeYou(int rank);
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    
    TheMolesWelcomeYouTables mTable;void addAttackBoost(BattleContext& ctx, bool& activated);
    bool basicActivated = false;
    bool skillActivated = false;
    bool ultimateActivated = false;
};