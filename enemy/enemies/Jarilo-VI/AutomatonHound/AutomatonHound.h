#pragma once

#include "..\..\..\Enemy.h"
#include "..\..\..\..\common\parameters\enemyParameters\Normal\automatonHound\AutomatonHoundTables.h"
#include "..\..\..\..\battle\damage\damageCalcs\enemiesCalc\Normal\AutomatonHound\AutomatonHoundDamageCalc.h"

enum{
    VERTICALSTRIKE,
    SELEFHEALINGMODULE,
    AUTOMATONHOUND_MAX
};

class AutomatonHound : public Enemy {
public:
    AutomatonHound();
    ~AutomatonHound() override;
    AutomatonHoundDamageCalc mDamageCalc;

    void act(BattleContext& ctx) override;
    void VerticalStrike(BattleContext& ctx);
    void SelfHealingModule(BattleContext& ctx);
    
private:
    AutomatonHoundTables mTable;
};
