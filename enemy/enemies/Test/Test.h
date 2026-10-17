#pragma once

#include "..\..\Enemy.h"
#include "..\..\..\common\parameters\enemyParameters\Normal\test\TestTables.h"
#include "..\..\..\battle\damage\damageCalcs\enemiesCalc\Normal\Test\TestDamageCalc.h"

class Test : public Enemy {
public:
    Test();
    ~Test() override;
    TestDamageCalc mDamageCalc;

    void act(BattleContext& ctx) override;
private:
    TestTables mTable;
};