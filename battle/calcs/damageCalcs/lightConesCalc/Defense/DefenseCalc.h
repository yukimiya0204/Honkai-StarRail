#pragma once

#include "../../../Calc.h"
#include "../../../../../common/parameters/lightconeParameters/preservation/DefenseTables/DefenseTables.h"

/* 追加: 光円錐「防衛」に対応する回復計算の実装をまとめる。 */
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