#include "BailuDamageCalc.h"


BailuDamageCalc::BailuDamageCalc() {}

BailuDamageCalc::~BailuDamageCalc() {}

void BailuDamageCalc::SetTable(void* table)
{
    mTable = static_cast<BailuTables*>(table);
}


float BailuDamageCalc::Damage(
    Character* c,
    Enemy* e,
    AttackType type,
    int HitCount,
    bool isCrit, float parameter1, float parameter2,
    BattleContext& ctx)
{
    switch(type)
    {
        case Basic: 
            return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
        default:
            return 0.0f;
    }
}


float BailuDamageCalc::Basic_DamageCalc(
    Character* c, Enemy* e,
    int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
    float dmg = Damage_calc
    (
        BaseDmg_calc(c->status.RealAtk, mTable->Bailu_BasicTrajectoryTable.Get(), 0.0f),
        DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
        DamageCoefficient_calc(c->status.Lightning_DMG_Boost, c->status.Basic_DMG_Boost),
        WeakMultiplier(c->status.Weaken),
        DamageCalc_defMultiplier(e->status.Level,
        c->status.Level, e->status.RealDef, 0.0f, c->status.def_Ignore),
        AttributeRes_calc(e->status.Lightning_RES, c->status.Lightning_RES_PEN),
        DMGTaken_calc(e->status.Lightning_DMG_Taken, c->status.Basic_DMG_Taken),
        DMG_Mitigation_Multiplier(e->buffs),
        BreakMulti_calc(e->status.Toughness),
        &e->getStatus()
    );
    return dmg;
}
