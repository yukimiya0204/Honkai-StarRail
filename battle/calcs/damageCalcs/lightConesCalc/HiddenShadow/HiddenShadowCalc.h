#pragma once

#include "../../../Calc.h"
#include "../../../../../common/parameters/lightconeParameters/nihility/hiddenShadowTables/HiddenShadowTables.h"

//@class : HiddenShadowDamageCalc : 光円錐「匿影」に対応するダメージ計算
//
//@class : detail : 実装済み
// @@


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
        bool isCrit, float parameter1, float parameter2) override;
private:

    float Additional1_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2) override;
};