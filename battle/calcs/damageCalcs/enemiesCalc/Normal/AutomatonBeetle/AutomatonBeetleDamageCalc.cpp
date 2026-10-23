#include "AutomatonBeetleDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

AutomatonBeetleDamageCalc::AutomatonBeetleDamageCalc() {
}

AutomatonBeetleDamageCalc::~AutomatonBeetleDamageCalc() {
}

float AutomatonBeetleDamageCalc::EnemyDamage(Character* c, Enemy* e,
    ActType type, int HitCount,
    bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {
    switch (type) {
    case ActType::ActType_1:
        return UnstableForcefieldDamage(c, e, HitCount, isCrit, ctx);
    default:
        return 0.0f;
    }
}

float AutomatonBeetleDamageCalc::UnstableForcefieldDamage(Character* c, Enemy* e,
    int HitCount,
    bool isCrit, BattleContext& ctx) {

    float dmg = Damage_calc(
        BaseDmg_calc(e->status.Atk, mTable.getAttackRate(), 0),
        DamageCalc_critMultiplier(isCrit, e->status.CritDmg),
        DamageCoefficient_calc(e->status.Physical_DMG_Boost, 0.0f),
        WeakMultiplier(e->status.Weaken),
        DamageCalc_defMultiplier(c->status.Level,
        e->status.Level, c->status.RealDef, 0.0f, e->status.def_Ignore),
        AttributeRes_calc(c->status.Physical_RES, e->status.Physical_RES_PEN),
        DMGTaken_calc(e->status.Physical_DMG_Taken, 0.0f),
        DMG_Mitigation_Multiplier(c->buffs),
        0.9f,
        &c->status
    );
    printf("UnstableForcefieldDamage: dmg = %f\n", dmg);    
    return dmg;
}