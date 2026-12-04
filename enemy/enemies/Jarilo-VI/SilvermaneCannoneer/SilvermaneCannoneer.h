#pragma once
#include "..\..\..\Enemy.h"
#include "..\..\..\..\common\parameters\enemyParameters\Normal\silvermaneCannoneer\SilvermaneCannoneerTables.h"
#include "..\..\..\..\battle\calcs\damageCalcs\enemiesCalc\Normal\SilvermaneCannoneer\SilvermaneCannoneerDamageCalc.h"

enum{
    BARRAGE,
    COVERINGSUPPORT,
    SILVERMANECANNONEER_MAX
};
//@class : SilvermaneCannoneer :
//
//@class : detail
// @@
//
//@class public
// @func : Barrage
// @func : CoveringSupport

class SilvermaneCannoneer : public Enemy {
public:
    SilvermaneCannoneer();
    ~SilvermaneCannoneer() override;
    SilvermaneCannoneerDamageCalc mDamageCalc;

    void act() override;
    void followUp(Character& target, int select) override;
    void Barrage();
    void CoveringSupport(int idx);
private:
    SilvermaneCannoneerTables mTable;
};

