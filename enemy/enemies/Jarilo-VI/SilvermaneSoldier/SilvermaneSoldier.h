#pragma once
#include "..\..\..\Enemy.h"
#include "..\..\..\..\common\parameters\enemyParameters\Normal\silvermaneSoldier\SilvermaneSoldierTables.h"
#include "..\..\..\..\battle\calcs\damageCalcs\enemiesCalc\Normal\SilvermaneSoldier\SilvermaneSoldierDamageCalc.h"
//@class : SilvermaneSoldier :
//
//@class : detail
// @@
//
//@class public
// @func : TirelessCharge

class SilvermaneSoldier : public Enemy {
public:
    SilvermaneSoldier();
    ~SilvermaneSoldier() override;
    SilvermaneSoldierDamageCalc mDamageCalc;

    void act() override;
    void TirelessCharge(Character& c); 
private:
    SilvermaneSoldierTables mTable;
};

