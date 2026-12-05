#pragma once

#include "../../../Calc.h"
#include "../../../../../common/parameters/lightconeParameters/nihility/weWillMeetAgainTables/WeWillMeetAgainTables.h"

class Character;
class Enemy;

//@class : WeWillMeetAgainDamageCalc : 光円錐「またお会いしましょう」に対応するダメージ計算
//
//@class : detail : 実装済み
// @@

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
        bool isCrit, float parameter1, float parameter2) override;
private:

    float Additional1_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2) override;
};