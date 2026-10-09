#include "BladeDamageCalc.h"
#include "../../../../../../character/characters/destruction/blade/Blade.h"

BladeDamageCalc::BladeDamageCalc() {}
BladeDamageCalc::~BladeDamageCalc() {}

float BladeDamageCalc::Damage(Character* c, Enemy* e, AttackType type,
    int HitCount, bool isCrit, BattleContext& ctx)
{

	switch(type)
	{
		case Basic:
            return Basic_DamageCalc(c, e, HitCount, isCrit, ctx);
		case EnhancedBasic: 
            return EnhancedBasic_DamageCalc(c, e, HitCount, isCrit, ctx);
		case EnhancedBasic_Adjacent:
            return EnhancedBasicAdjacent_DamageCalc(c, e, HitCount, isCrit, ctx);
        case Ultimate:
            return Ult_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Ultimate_Adjacent:
            return UltAdjacent_DamageCalc(c, e, HitCount, isCrit, ctx);
        case FollowUp:
            return FollowUp_DamageCalc(c, e, HitCount, isCrit, ctx);
		default: return 0.0f;
	}
}


float BladeDamageCalc::Basic_DamageCalc(
    Character* c, Enemy* e, int HitCount, 
    bool isCrit, BattleContext& ctx)
{
    float dmg = Damage_calc
    (
        BaseDmg_calc(c->status.RealAtk, mTable.Blade_BasicTrajectoryTable.Get(), 0.0f),
        DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
        DamageCoefficient_calc(c->status.Fire_DMG_Boost, c->status.Basic_DMG_Boost),
        WeakMultiplier(c->status.Weaken),
        DamageCalc_defMultiplier(e->status.Level,
        c->status.Level, e->status.RealDef, 0.0f, c->status.def_Ignore),
        AttributeRes_calc(e->status.Fire_RES, c->status.Fire_RES_PEN),
        DMGTaken_calc(c->status.Fire_DMG_Taken, c->status.Basic_DMG_Taken),
        DMG_Mitigation_Multiplier(e->buffs),
        BreakMulti_calc(e->status.Toughness),
        &e->getStatus()
    );
    return dmg;
}

float BladeDamageCalc::EnhancedBasic_DamageCalc(
    Character* c, Enemy* e, int HitCount, 
    bool isCrit, BattleContext& ctx)
{
    float dmg = Damage_calc
    (
        BaseDmg_calc(c->status.RealAtk, mTable.Blade_EnhancedBasicTrajectoryTable.Get(), 0.0f),
        DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
        DamageCoefficient_calc(c->status.Fire_DMG_Boost, c->status.Ult_DMG_Boost),
        WeakMultiplier(c->status.Weaken),
        DamageCalc_defMultiplier(e->status.Level,
        c->status.Level,  e->status.RealDef, 0.0f, c->status.def_Ignore),
        AttributeRes_calc(e->status.Fire_RES, c->status.Fire_RES_PEN),
        DMGTaken_calc(c->status.Fire_DMG_Taken, c->status.Ult_DMG_Taken),
        DMG_Mitigation_Multiplier(e->buffs),
        BreakMulti_calc(e->status.Toughness),
        &e->getStatus()
    );
    return dmg;
}

float BladeDamageCalc::EnhancedBasicAdjacent_DamageCalc(
    Character* c, Enemy* e, int HitCount, 
    bool isCrit, BattleContext& ctx)
{
    float dmg = Damage_calc
                (
                    BaseDmg_calc(c->status.RealAtk, mTable.Blade_EnhancedBasicAdjacentTrajectoryTable.Get(), 0.0f),
                    DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                    DamageCoefficient_calc(c->status.Fire_DMG_Boost, c->status.Ult_DMG_Boost),
                    WeakMultiplier(c->status.Weaken),
                    DamageCalc_defMultiplier(e->status.Level,
                    c->status.Level,  e->status.RealDef, 0.0f, c->status.def_Ignore),
                    AttributeRes_calc(e->status.Fire_RES, c->status.Fire_RES_PEN),
                    DMGTaken_calc(c->status.Fire_DMG_Taken, c->status.Ult_DMG_Taken),
                    DMG_Mitigation_Multiplier(e->buffs),
                    BreakMulti_calc(e->status.Toughness),
                    &e->getStatus()
                );
    return dmg;
}

float BladeDamageCalc::Ult_DamageCalc(
    Character* c, Enemy* e, int HitCount, 
    bool isCrit, BattleContext& ctx)
{
    Blade* blade = static_cast<Blade*>(c);

    float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.RealAtk, mTable.Blade_UltTrajectoryTable.Get(), BaseDmg_Additive_calc(c, ctx, e, "ult"))
            + BaseDmg_calc(blade->ultHpAmount, mTable.Blade_UltHpTotalTrajectoryTable.Get(), BaseDmg_Additive_calc(c, ctx, e, "ult")),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(c->status.Fire_DMG_Boost, c->status.Ult_DMG_Boost),
            WeakMultiplier(c->status.Weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level,  e->status.RealDef, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(e->status.Fire_RES, c->status.Fire_RES_PEN),
            DMGTaken_calc(c->status.Fire_DMG_Taken, c->status.Ult_DMG_Taken),
            DMG_Mitigation_Multiplier(e->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->getStatus()
        );
    return dmg;
}

float BladeDamageCalc::UltAdjacent_DamageCalc(
    Character* c, Enemy* e, int HitCount, 
    bool isCrit, BattleContext& ctx)
{

    Blade* blade = static_cast<Blade*>(c);

    float dmg = Damage_calc
    (
                BaseDmg_calc(c->status.RealAtk, mTable.Blade_UltAdjacentTrajectoryTable.Get(), BaseDmg_Additive_calc(blade, ctx, e, "ult"))
                + BaseDmg_calc(blade->ultHpAmount, 0.0f, BaseDmg_Additive_calc(blade, ctx, e, "ult")),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Fire_DMG_Boost, c->status.Ult_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level,  e->status.RealDef, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Fire_RES, c->status.Fire_RES_PEN),
                DMGTaken_calc(c->status.Fire_DMG_Taken, c->status.Ult_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->getStatus()
            );
    return dmg;
}

float BladeDamageCalc::FollowUp_DamageCalc(
    Character* c, Enemy* e, int HitCount, 
    bool isCrit, BattleContext& ctx)
{
    float dmg = Damage_calc
                (
                    BaseDmg_calc(c->status.MaxHp, mTable.Blade_FollowUpTrajectoryTable.Get(), 0.0f),
                    DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                    DamageCoefficient_calc(c->status.Fire_DMG_Boost, c->status.Basic_DMG_Boost),
                    WeakMultiplier(c->status.Weaken),
                    DamageCalc_defMultiplier(e->status.Level,
                    c->status.Level, e->status.RealDef, 0.0f, c->status.def_Ignore),
                    AttributeRes_calc(e->status.Fire_RES, c->status.Fire_RES_PEN),
                    DMGTaken_calc(c->status.Fire_DMG_Taken, c->status.Basic_DMG_Taken),
                    DMG_Mitigation_Multiplier(e->buffs),
                    BreakMulti_calc(e->status.Toughness),
                    &e->getStatus()
                );
    return dmg;
}

float BladeDamageCalc::Basic_HitCount(int hitCount)
{
    switch(hitCount)
    {
        case 0: 
        case 1: return mTable.Blade_BasicTrajectoryTable.Get() * 0.50f;
        default: return 0.0f;
    }
}