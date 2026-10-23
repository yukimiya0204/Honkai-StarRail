#include "WeltDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

WeltDamageCalc::WeltDamageCalc() {}
WeltDamageCalc::~WeltDamageCalc() {}

void WeltDamageCalc::SetTable(void* table)
{
    mTable = static_cast<WeltTables*>(table);
}

float WeltDamageCalc::Damage(Character* c, Enemy* e, AttackType type, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{

	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Skill: return Skill_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Ultimate: return Ult_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Additional1: return Additional1_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Additional2: return Additional2_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Additional3: return Additional3_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		default: return 0.0f;
	}
}

float WeltDamageCalc::Basic_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.RealAtk, mTable->Welt_BasicTrajectoryTable.Get(), 0),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(c->status.Imaginary_DMG_Boost, c->status.Basic_DMG_Boost),
            WeakMultiplier(c->status.Weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level,  e->status.Def, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(e->status.Imaginary_RES, c->status.Imaginary_RES_PEN),
            DMGTaken_calc(c->status.Imaginary_DMG_Taken, c->status.Basic_DMG_Taken),
            DMG_Mitigation_Multiplier(e->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->status
        );
		return dmg;
}

float WeltDamageCalc::Skill_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.RealAtk, mTable->Welt_SkillTrajectoryTable.Get(), 0),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(c->status.Imaginary_DMG_Boost, c->status.Skill_DMG_Boost),
            WeakMultiplier(c->status.Weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level,  e->status.Def, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(e->status.Imaginary_RES, c->status.Imaginary_RES_PEN),
            DMGTaken_calc(c->status.Imaginary_DMG_Taken, c->status.Skill_DMG_Taken),
            DMG_Mitigation_Multiplier(e->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->status
        );
	return dmg;
}

float WeltDamageCalc::Ult_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
                (
                    BaseDmg_calc(c->status.RealAtk, Ult_HitCount(HitCount), BaseDmg_Additive_calc(c, ctx, e, "ult")),
                    DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                    DamageCoefficient_calc(c->status.Imaginary_DMG_Boost, c->status.Ult_DMG_Boost),
                    WeakMultiplier(c->status.Weaken),
                    DamageCalc_defMultiplier(e->status.Level,
                    c->status.Level,  e->status.Def, 0.0f, c->status.def_Ignore),
                    AttributeRes_calc(e->status.Imaginary_RES, c->status.Imaginary_RES_PEN),
                    DMGTaken_calc(c->status.Imaginary_DMG_Taken, c->status.Ult_DMG_Taken),
                    DMG_Mitigation_Multiplier(e->buffs),
                    BreakMulti_calc(e->status.Toughness),
                    &e->status
                );
	return dmg;
}

float WeltDamageCalc::Additional1_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.RealAtk, mTable->Welt_GiftTrajectoryTable.Get(), 0),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(c->status.Imaginary_DMG_Boost, c->status.Additional_DMG_Boost),
            WeakMultiplier(c->status.Weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level,  e->status.Def, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(e->status.Imaginary_RES, c->status.Imaginary_RES_PEN),
            DMGTaken_calc(c->status.Imaginary_DMG_Taken, c->status.Additional_DMG_Taken),
            DMG_Mitigation_Multiplier(e->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->status
        );
    return dmg;
}

float WeltDamageCalc::Additional2_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.RealAtk, mTable->Welt_BasicTrajectoryTable.Get() * Additional2MultiplierForBasic, 0),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(c->status.Imaginary_DMG_Boost, c->status.Additional_DMG_Boost),
            WeakMultiplier(c->status.Weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level,  e->status.Def, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(e->status.Imaginary_RES, c->status.Imaginary_RES_PEN),
            DMGTaken_calc(c->status.Imaginary_DMG_Taken, c->status.Additional_DMG_Taken),
            DMG_Mitigation_Multiplier(e->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->status
        );
    return dmg;	
}

float WeltDamageCalc::Additional3_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.RealAtk, mTable->Welt_SkillTrajectoryTable.Get() * Additional2MultiplierForSkill, 0),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(c->status.Imaginary_DMG_Boost, c->status.Additional_DMG_Boost),
            WeakMultiplier(c->status.Weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level,  e->status.Def, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(e->status.Imaginary_RES, c->status.Imaginary_RES_PEN),
            DMGTaken_calc(c->status.Imaginary_DMG_Taken, c->status.Additional_DMG_Taken),
            DMG_Mitigation_Multiplier(e->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->status
        );
    return dmg;	
}

float WeltDamageCalc::Ult_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
			return mTable->Welt_UltTrajectoryTable.Get() * 0.10f;
		case 1:
			return mTable->Welt_UltTrajectoryTable.Get() * 0.90f;
		default:
			return 0.0f;
	}
}
