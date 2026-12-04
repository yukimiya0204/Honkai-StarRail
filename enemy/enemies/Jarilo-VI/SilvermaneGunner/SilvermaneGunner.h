#pragma once

#include "..\..\..\Enemy.h"
#include "..\..\..\..\common\parameters\enemyParameters\Normal\silvermaneGunner\SilvermaneGunnerTables.h"
#include "..\..\..\..\battle\calcs\damageCalcs\enemiesCalc\Normal\SilvermaneGunner\SilvermaneGunnerDamageCalc.h"
//@class : SilvermaneGunner :
//
//@class : detail
// @@
//
//@class public
// @func : Piercing_Grenade

class SilvermaneGunner : public Enemy {
public:
    SilvermaneGunner();
    ~SilvermaneGunner() override;
    SilvermaneGunnerDamageCalc mDamageCalc;

    void act(BattleContext& ctx) override;
    void Piercing_Grenade(Character& c, BattleContext& ctx);
private:
    SilvermaneGunnerTables mTable;
};



