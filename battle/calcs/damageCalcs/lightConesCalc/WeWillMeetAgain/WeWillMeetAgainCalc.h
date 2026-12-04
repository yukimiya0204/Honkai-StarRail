#pragma once

#include "../../../Calc.h"
#include "../../../../../common/parameters/lightconeParameters/nihility/weWillMeetAgainTables/WeWillMeetAgainTables.h"

//@class : WeWillMeetAgainDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : Damage
// @func : Additional1_DamageCalc

class WeWillMeetAgainDamageCalc : public Calc {
public:
    WeWillMeetAgainDamageCalc();
    virtual ~WeWillMeetAgainDamageCalc();

    WeWillMeetAgainTables mTable; 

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