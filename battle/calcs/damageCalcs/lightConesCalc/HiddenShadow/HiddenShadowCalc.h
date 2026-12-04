#pragma once

#include "../../../Calc.h"
#include "../../../../../common/parameters/lightconeParameters/nihility/hiddenShadowTables/HiddenShadowTables.h"

//@class : HiddenShadowDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : Damage
// @func : Additional1_DamageCalc

class HiddenShadowDamageCalc : public Calc {
public:
    HiddenShadowDamageCalc();
    virtual ~HiddenShadowDamageCalc();

    HiddenShadowTables mTable; 
    

    float Damage(
        Character* c,
        Enemy* e,
        AttackType type,
        int HitCount,
        bool isCrit, float parameter1, float parameter2,
        BattleContext& ctx) override;
private:

    float Additional1_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
};