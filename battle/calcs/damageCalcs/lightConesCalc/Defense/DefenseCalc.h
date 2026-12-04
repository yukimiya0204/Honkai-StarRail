#pragma once

#include "../../../Calc.h"
#include "../../../../../common/parameters/lightconeParameters/preservation/defenseTables/DefenseTables.h"

/* 追加: 光円錐「防衛」に対応する回復計算の実装をまとめる。 */
//@class : DefenseCalc :
//
//@class : detail
// @@
//
//@class public
// @func : Heal
// @func : Ultimate_HealCalc

class DefenseCalc : public Calc {
public:
    DefenseCalc();
    virtual ~DefenseCalc();

    DefenseTables mTable; 
    

    float Heal(
        Status& healer, 
        Status& target,
        HealType type,
        float parameter1,
        float parameter2
    ) override;

private:

    float Ultimate_HealCalc(
        Status& healer, 
        Status& target,
        float parameter1, float parameter2) override;
};