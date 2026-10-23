#include "YanqingDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"
YanqingDamageCalc::YanqingDamageCalc() {}
YanqingDamageCalc::~YanqingDamageCalc() {}

void YanqingDamageCalc::SetTable(void* table)
{
    mTable = static_cast<YanqingTables*>(table);
}

float YanqingDamageCalc::Damage(Character* c, Enemy* e, AttackType type, 
	int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{

	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Skill: return Skill_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Ultimate: return Ult_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case FollowUp: return FollowUp_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Additional1: return Additional1_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
        default: return 0.0f;
	}
}

float YanqingDamageCalc::Basic_DamageCalc(Character* c, Enemy* e, int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, Basic_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Ice_DMG_Boost, c->status.Basic_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Ice_RES, c->status.Ice_RES_PEN),
                DMGTaken_calc(c->status.Ice_DMG_Taken, c->status.Basic_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
	return dmg;
}

float YanqingDamageCalc::Skill_DamageCalc(Character* c, Enemy* e, int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, Skill_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Ice_DMG_Boost, c->status.Skill_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Ice_RES, c->status.Ice_RES_PEN),
                DMGTaken_calc(c->status.Ice_DMG_Taken, c->status.Skill_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
	return dmg;
}

float YanqingDamageCalc::Ult_DamageCalc(Character* c, Enemy* e, int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, mTable->Yanqing_UltTrajectoryTable.Get(), BaseDmg_Additive_calc(c, ctx, e, "ult")),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Ice_DMG_Boost, c->status.Ult_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Ice_RES, c->status.Ice_RES_PEN),
                DMGTaken_calc(c->status.Ice_DMG_Taken, c->status.Ult_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
	return dmg;
}

float YanqingDamageCalc::FollowUp_DamageCalc(Character* c, Enemy* e, int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, mTable->Yanqing_GiftFollowUpTrajectoryTable.Get(), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Ice_DMG_Boost, c->status.Follow_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Ice_RES, c->status.Ice_RES_PEN),
                DMGTaken_calc(c->status.Ice_DMG_Taken, c->status.Follow_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
	return dmg;
}

float YanqingDamageCalc::Additional1_DamageCalc(Character* c, Enemy* e, int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, mTable->Yanqing_GiftAdditionalTrajectoryTable.Get(), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Ice_DMG_Boost, c->status.Additional_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Ice_RES, c->status.Ice_RES_PEN),
                DMGTaken_calc(c->status.Ice_DMG_Taken, c->status.Additional_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
	return dmg;
}


float YanqingDamageCalc::Basic_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
			return mTable->Yanqing_BasicTrajectoryTable.Get() * 0.50f;
		case 1:
		case 2:
			return mTable->Yanqing_BasicTrajectoryTable.Get() * 0.25f;
		default:
			return 0.0f;
	}
}

float YanqingDamageCalc::Skill_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
		case 1:
		case 2:
		case 3:
			return mTable->Yanqing_SkillTrajectoryTable.Get() * 0.25f;
		default:
			return 0.0f;
	}
}
