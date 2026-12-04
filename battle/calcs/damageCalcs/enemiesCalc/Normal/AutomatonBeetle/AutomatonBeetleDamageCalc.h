#pragma once
#include "../../../../Calc.h"
#include "../../../../../../common/parameters/enemyParameters/Normal/automatonBeetle/AutomatonBeetleTables.h"
//@class : AutomatonBeetleDamageCalc :
//
//@class : detail
// @@

class AutomatonBeetleDamageCalc : public Calc {
public:
    AutomatonBeetleDamageCalc();
    ~AutomatonBeetleDamageCalc();

    AutomatonBeetleTables mTable;

    float EnemyDamage(Character* c, Enemy* e,
        ActType type, int HitCount,
        bool isCrit, float parameter1, float parameter2);
private:
    float UnstableForcefieldDamage(Character* c, Enemy* e,
        int HitCount,
        bool isCrit);
    
    
};