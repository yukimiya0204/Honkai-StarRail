
#pragma once

#include "..\..\..\Enemy.h"
#include "..\..\..\..\common\parameters\enemyParameters\Normal\silvermaneSoldier\SilvermaneSoldierTables.h"
#include "..\..\..\..\battle\damage\damageCalcs\enemiesCalc\Normal\SilvermaneSoldier\SilvermaneSoldierDamageCalc.h"

class SilvermaneSoldier : public Enemy {
public:
    SilvermaneSoldier();
    ~SilvermaneSoldier() override;
    SilvermaneSoldierDamageCalc mDamageCalc;

    void act(BattleContext& ctx) override;
    void TirelessCharge(Character& c, BattleContext& ctx); 
private:
    SilvermaneSoldierTables mTable;
};

