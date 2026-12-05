#pragma once

#include "../../../Calc.h"
#include "../../../../../common/parameters/lightconeParameters/preservation/defenseTables/DefenseTables.h"


//@class : DefenseCalc : [防衛]光円錐に対応する回復計算
//
//@class : detail : 実装済み
// @@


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