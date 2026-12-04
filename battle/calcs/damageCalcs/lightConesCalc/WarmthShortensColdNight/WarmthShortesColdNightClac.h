#pragma once

#include "../../../Calc.h"
#include "../../../../../common/parameters/lightconeParameters/abundance/warmthShortensColdNightsTables/WarmthShortensColdNightsTables.h"
    
//@class : WarmthShortensColdNightCalc : 光円錐「暖かい夜は長くない」に対応する回復計算
//
//@class : detail : 実装済み
// @@


class WarmthShortensColdNightCalc : public Calc {
public:
    WarmthShortensColdNightCalc();
    virtual ~WarmthShortensColdNightCalc();

    WarmthShortensColdNightsTables mTable; 
    

    float Heal(
        Status& healer, 
        Status& target,
        HealType type,
        float parameter1,
        float parameter2
    ) override;

private:

    float Basic_HealCalc(
        Status& healer,
        Status& target,
        float parameter1, float parameter2) override;

    float Skill_HealCalc(
        Status& healer, 
        Status& target,
        float parameter1, float parameter2) override;
};