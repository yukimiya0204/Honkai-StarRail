#pragma once

#include "../../../Calc.h"
#include "../../../../../common/parameters/lightconeParameters/abundance/warmthShortensColdNightsTables/WarmthShortensColdNightsTables.h"

/* 追加: 光円錐「防衛」に対応する回復計算の実装をまとめる。 */
//@class : WarmthShortensColdNightCalc :
//
//@class : detail
// @@
//
//@class public
// @func : Heal
// @func : Basic_HealCalc
// @func : Skill_HealCalc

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