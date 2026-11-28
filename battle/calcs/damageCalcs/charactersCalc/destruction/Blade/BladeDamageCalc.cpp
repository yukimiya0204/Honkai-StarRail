#include "BladeDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

BladeDamageCalc::BladeDamageCalc() {}
BladeDamageCalc::~BladeDamageCalc() {}

void BladeDamageCalc::SetTable(void* table)
{
    mTable = static_cast<BladeTables*>(table);
}

float BladeDamageCalc::Damage(Character* c, Enemy* e, AttackType type,
    int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{

	switch(type)
	{
		case Basic:
            return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case EnhancedBasic: 
            return EnhancedBasic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case EnhancedBasic_Adjacent:
            return EnhancedBasicAdjacent_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
        case Ultimate:
            return Ult_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Ultimate_Adjacent:
            return UltAdjacent_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
        case FollowUp:
            return FollowUp_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		default: return 0.0f;
	}
}


float BladeDamageCalc::Basic_DamageCalc(
    Character* c, Enemy* e, int HitCount, 
    bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
    float dmg = Damage_calc
    (
        BaseDmg_calc(c->status.realAtk, mTable->getBasicTrajectoryMultiplier(), 0.0f),
        DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
        DamageCoefficient_calc(c->status.fire_DMG_Boost, c->status.basic_DMG_Boost),
        WeakMultiplier(c->status.weaken),
        DamageCalc_defMultiplier(e->status.Level,
        c->status.Level, e->status.realDef, 0.0f, c->status.def_Ignore),
        AttributeRes_calc(e->status.fire_RES, c->status.fire_RES_PEN),
        DMGTaken_calc(c->status.fire_DMG_Taken, c->status.basic_DMG_Taken),
        DMG_Mitigation_Multiplier(e->buffs),
        BreakMulti_calc(e->status.Toughness),
        &e->status
    );
    return dmg;
}

float BladeDamageCalc::EnhancedBasic_DamageCalc(
    Character* c, Enemy* e, int HitCount, 
    bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
    float dmg = Damage_calc
    (
        BaseDmg_calc(c->status.realAtk, mTable->getEnhancedBasicTrajectoryMultiplier(), 0.0f),
        DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
        DamageCoefficient_calc(c->status.fire_DMG_Boost, c->status.ult_DMG_Boost),
        WeakMultiplier(c->status.weaken),
        DamageCalc_defMultiplier(e->status.Level,
        c->status.Level,  e->status.realDef, 0.0f, c->status.def_Ignore),
        AttributeRes_calc(e->status.fire_RES, c->status.fire_RES_PEN),
        DMGTaken_calc(c->status.fire_DMG_Taken, c->status.ult_DMG_Taken),
        DMG_Mitigation_Multiplier(e->buffs),
        BreakMulti_calc(e->status.Toughness),
        &e->status
    );
    return dmg;
}

float BladeDamageCalc::EnhancedBasicAdjacent_DamageCalc(
    Character* c, Enemy* e, int HitCount, 
    bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
    float dmg = Damage_calc
                (
                    BaseDmg_calc(c->status.realAtk, mTable->getEnhancedBasicAdjacentTrajectoryMultiplier(), 0.0f),
                    DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                    DamageCoefficient_calc(c->status.fire_DMG_Boost, c->status.ult_DMG_Boost),
                    WeakMultiplier(c->status.weaken),
                    DamageCalc_defMultiplier(e->status.Level,
                    c->status.Level,  e->status.realDef, 0.0f, c->status.def_Ignore),
                    AttributeRes_calc(e->status.fire_RES, c->status.fire_RES_PEN),
                    DMGTaken_calc(c->status.fire_DMG_Taken, c->status.ult_DMG_Taken),
                    DMG_Mitigation_Multiplier(e->buffs),
                    BreakMulti_calc(e->status.Toughness),
                    &e->status
                );
    return dmg;
}

float BladeDamageCalc::Ult_DamageCalc(
    Character* c, Enemy* e, int HitCount, 
    bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
    float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.realAtk, mTable->getUltTrajectoryMultiplier(), BaseDmg_Additive_calc(c, ctx, e, "ult"))
            + BaseDmg_calc(parameter1, mTable->getUltHpTotalTrajectoryMultiplier(), BaseDmg_Additive_calc(c, ctx, e, "ult")),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(c->status.fire_DMG_Boost, c->status.ult_DMG_Boost),
            WeakMultiplier(c->status.weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level,  e->status.realDef, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(e->status.fire_RES, c->status.fire_RES_PEN),
            DMGTaken_calc(c->status.fire_DMG_Taken, c->status.ult_DMG_Taken),
            DMG_Mitigation_Multiplier(e->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->status
        );
    return dmg;
}

float BladeDamageCalc::UltAdjacent_DamageCalc(
    Character* c, Enemy* e, int HitCount, 
    bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{

    float dmg = Damage_calc
    (
                BaseDmg_calc(c->status.realAtk, mTable->getUltAdjacentTrajectoryMultiplier(), BaseDmg_Additive_calc(c, ctx, e, "ult"))
                + BaseDmg_calc(parameter1, mTable->getUltAdjacentHpTotalTrajectoryMultiplier(), BaseDmg_Additive_calc(c, ctx, e, "ult")),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.fire_DMG_Boost, c->status.ult_DMG_Boost),
                WeakMultiplier(c->status.weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level,  e->status.realDef, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.fire_RES, c->status.fire_RES_PEN),
                DMGTaken_calc(c->status.fire_DMG_Taken, c->status.ult_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
    return dmg;
}

float BladeDamageCalc::FollowUp_DamageCalc(
    Character* c, Enemy* e, int HitCount, 
    bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
    float followUpBoost = 0.0f;
    if(c->status.additionalAbility3_isOn) {followUpBoost = mTable->getAdditional3FollowUpBoost();}
    float dmg = Damage_calc
                (
                    BaseDmg_calc(c->status.MaxHp, mTable->getFollowUpTrajectoryMultiplier(), 0.0f),
                    DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                    DamageCoefficient_calc(c->status.fire_DMG_Boost, c->status.follow_DMG_Boost + followUpBoost),
                    WeakMultiplier(c->status.weaken),
                    DamageCalc_defMultiplier(e->status.Level,
                    c->status.Level, e->status.realDef, 0.0f, c->status.def_Ignore),
                    AttributeRes_calc(e->status.fire_RES, c->status.fire_RES_PEN),
                    DMGTaken_calc(c->status.fire_DMG_Taken, c->status.follow_DMG_Taken),
                    DMG_Mitigation_Multiplier(e->buffs),
                    BreakMulti_calc(e->status.Toughness),
                    &e->status
                );
    return dmg;
}

float BladeDamageCalc::Basic_HitCount(int hitCount)
{
    switch(hitCount)
    {
        case 0: 
        case 1: return mTable->getBasicTrajectoryMultiplier() * 0.50f;
        default: return 0.0f;
    }
}