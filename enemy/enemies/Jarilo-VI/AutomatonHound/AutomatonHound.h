#pragma once
#include "..\..\..\Enemy.h"
#include "..\..\..\..\common\parameters\enemyParameters\Normal\automatonHound\AutomatonHoundTables.h"
#include "..\..\..\..\battle\calcs\damageCalcs\enemiesCalc\Normal\AutomatonHound\AutomatonHoundDamageCalc.h"

enum{
    VERTICALSTRIKE,
    SELEFHEALINGMODULE
};
//@class : AutomatonHound :
//
//@class : detail
// @@
//
//@class public
// @func : VerticalStrike
// @func : SelfHealingModule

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
