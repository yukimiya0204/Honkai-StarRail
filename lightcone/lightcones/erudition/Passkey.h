#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/erudition/passkeyTables/PasskeyTables.h"
class Passkey : public LightCone {
public:
    Passkey(int rank);
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onEquip(BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;

private:
    
    PasskeyTables mTable;bool wasActivated;
};
