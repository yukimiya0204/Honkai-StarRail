#include "SilvermaneCannoneerDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

SilvermaneCannoneerDamageCalc::SilvermaneCannoneerDamageCalc() {}

SilvermaneCannoneerDamageCalc::~SilvermaneCannoneerDamageCalc() {}

float SilvermaneCannoneerDamageCalc::EnemyDamage(Character* c, Enemy* e, 
    ActType type, int HitCount,
    bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {
         switch(type) {
        case ActType_1: return Barrage(c, e, HitCount, isCrit, ctx);
        case ActType_2: return Barrage_Adjacent(c, e, HitCount, isCrit, ctx);
        case ActType_3: return followUp(c, e, HitCount, isCrit, ctx);
        default: return 0.0f;
    }
}

float SilvermaneCannoneerDamageCalc::Barrage(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx) {
    float dmg = Damage_calc(
        BaseDmg_calc(e->status.Atk, mTable.getAttackRate(), 0),
        DamageCalc_critMultiplier(isCrit, e->status.CritDmg),
        DamageCoefficient_calc(e->status.physical_DMG_Boost, 0.0f),
        WeakMultiplier(e->status.weaken),
        DamageCalc_defMultiplier(c->status.Level,
        e->status.Level, c->status.realDef, 0.0f, e->status.def_Ignore),
        AttributeRes_calc(c->status.physical_RES, e->status.physical_RES_PEN),
        DMGTaken_calc(e->status.physical_DMG_Taken, 0.0f),
        DMG_Mitigation_Multiplier(c->buffs),
        0.9f,
        &c->status
    );
    return dmg;
}

float SilvermaneCannoneerDamageCalc::Barrage_Adjacent(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx) {
    float dmg = Damage_calc(
        BaseDmg_calc(e->status.Atk, mTable.getAdjacentAttackRate(), 0),
        DamageCalc_critMultiplier(isCrit, e->status.CritDmg),
        DamageCoefficient_calc(e->status.physical_DMG_Boost, 0.0f),
        WeakMultiplier(e->status.weaken),
        DamageCalc_defMultiplier(c->status.Level,
        e->status.Level, c->status.realDef, 0.0f, e->status.def_Ignore),
        AttributeRes_calc(c->status.physical_RES, e->status.physical_RES_PEN),
        DMGTaken_calc(e->status.physical_DMG_Taken, 0.0f),
        DMG_Mitigation_Multiplier(c->buffs),
        0.9f,
        &c->status
    );
    return dmg;
}

float SilvermaneCannoneerDamageCalc::followUp(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx) {      
    float dmg = Damage_calc(
        BaseDmg_calc(e->status.Atk, 2.2f, 0),
        DamageCalc_critMultiplier(isCrit, e->status.CritDmg),
        DamageCoefficient_calc(e->status.physical_DMG_Boost, 0.0f),
        WeakMultiplier(e->status.weaken),
        DamageCalc_defMultiplier(c->status.Level,
        e->status.Level, c->status.realDef, 0.0f, e->status.def_Ignore),
        //次は属性耐性係数から
        AttributeRes_calc(c->status.physical_RES, e->status.physical_RES_PEN),
        DMGTaken_calc(e->status.physical_DMG_Taken, 0.0f),
        DMG_Mitigation_Multiplier(c->buffs),
        0.9f,
        &c->status
    );
    return dmg;
}


