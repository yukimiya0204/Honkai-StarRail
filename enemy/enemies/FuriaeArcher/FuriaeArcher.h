#pragma once
#include "..\..\Enemy.h"
#include "..\..\..\common\parameters\enemyParameters\Normal\furiaeArcher\FuriaeArcherTables.h"
#include "..\..\..\battle\calcs\damageCalcs\enemiesCalc\Normal\FuriaeArcher\FuriaeArcherDamageCalc.h"
//@class : FuriaeArcher :
//
//@class : detail
// @@
//
//@class public

class FuriaeArcher : public Enemy {
public:
    FuriaeArcher();
    ~FuriaeArcher() override;
    FuriaeArcherDamageCalc mDamageCalc;

    void act() override;
    int skillHit;
    bool isArmer;
    int armerStack; 
private:
    FuriaeArcherTables mTable;
};