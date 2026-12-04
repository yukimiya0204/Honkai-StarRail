#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/abundance/BailuTables/BailuTables.h"
//@class : BailuDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : Damage
// @func : Heal
// @func : Basic_DamageCalc
// @func : Skill_HealCalc
// @func : Ultimate_HealCalc
// @func : Gift1_HealCalc
// @func : Gift2_HealCalc

class BailuDamageCalc : public Calc {
public:
    BailuDamageCalc();
    virtual ~BailuDamageCalc();

    void SetTable(void* table) override;

    float Damage(
        Character* c,
        Enemy* e,
        AttackType type,
        int HitCount,
        bool isCrit, float parameter1, float parameter2,
        BattleContext& ctx) override;
    float Heal(
        Status& healer, 
        Status& target,
        HealType type,
        float parameter1,
        float parameter2) override;
private:
    BailuTables* mTable;

    float Basic_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
    float Skill_HealCalc(
        Status& healer, 
        Status& target,
        float parameter1, float parameter2) override;
    float Ultimate_HealCalc(
        Status& healer, 
        Status& target,
        float parameter1, float parameter2) override;
    float Gift1_HealCalc(
        Status& applier,
        Status& target,
        float parameter1, float parameter2) override;
    float Gift2_HealCalc(
        Status& applier,
        Status& target,
        float parameter1, float parameter2) override;
};