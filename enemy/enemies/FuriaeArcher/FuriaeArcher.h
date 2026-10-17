#pragma once

#include "..\..\Enemy.h"
#include "..\..\..\common\parameters\enemyParameters\Normal\furiaeArcher\FuriaeArcherTables.h"
#include "..\..\..\battle\damage\damageCalcs\enemiesCalc\Normal\FuriaeArcher\FuriaeArcherDamageCalc.h"

class FuriaeArcher : public Enemy {
public:
    FuriaeArcher();
    ~FuriaeArcher() override;
    FuriaeArcherDamageCalc mDamageCalc;

    void act(BattleContext& ctx) override;
    int skillHit;
    bool isArmer;
    int ArmerStack; 
private:
    FuriaeArcherTables mTable;
};