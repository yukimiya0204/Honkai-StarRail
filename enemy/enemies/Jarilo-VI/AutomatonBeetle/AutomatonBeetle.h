// include/enemy/enemies/AutomatonBeetle.h
#pragma once


#include "..\..\..\Enemy.h"
#include "..\..\..\..\common\parameters\enemyParameters\Normal\automatonBeetle\AutomatonBeetleTables.h"
#include "..\..\..\..\battle\calcs\damageCalcs\enemiesCalc\Normal\AutomatonBeetle\AutomatonBeetleDamageCalc.h"
//@class : AutomatonBeetle :
//
//@class : detail
// @@
//
//@class public
// @func : takeDamage

class AutomatonBeetle : public Enemy {
public:
    AutomatonBeetle();
    ~AutomatonBeetle() override;
    AutomatonBeetleDamageCalc mDamageCalc;

    void act() override;
    void takeDamage(int dmg, Character* source,
                     std::string type) override;
    void checkTargetable() override;
    bool haveShield;
private:
    AutomatonBeetleTables mTable;
};