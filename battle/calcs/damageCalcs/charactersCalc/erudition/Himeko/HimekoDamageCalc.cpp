#include "HimekoDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

HimekoDamageCalc::HimekoDamageCalc() {}

HimekoDamageCalc::~HimekoDamageCalc() {}

void HimekoDamageCalc::SetTable(void* table)
{
    mTable = static_cast<HimekoTables*>(table);
}

float HimekoDamageCalc::Damage(
	Character* c,
	Enemy* e,
	AttackType type,
	int HitCount,
	bool isCrit, float parameter1, float parameter2,
	BattleContext& ctx)
{
	Status trajectoryStatus = c->status;
	mTable->Inititalize(&trajectoryStatus);

	switch(type)
	{
		case Basic:
			return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Skill:
			return Skill_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Skill_Adjacent:
			return SkillAdjacent_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Ultimate:
			return Ult_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case FollowUp:
			return FollowUp_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		default:
			return 0.0f;
	}
}

float HimekoDamageCalc::Basic_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.realAtk, mTable->getBasicTrajectoryMultiplier() * Basic_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.fire_DMG_Boost, c->status.basic_DMG_Boost),
                WeakMultiplier(c->status.weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.fire_RES, c->status.fire_RES_PEN),
                DMGTaken_calc(c->status.fire_DMG_Taken, c->status.basic_DMG_Taken),
                DMG_Mitigation_Multiplier(c->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
	return dmg;
}

float HimekoDamageCalc::Skill_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.realAtk, mTable->getSkillSingleTrajectoryMultiplier() * Skill_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.fire_DMG_Boost, c->status.skill_DMG_Boost),
                WeakMultiplier(c->status.weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.fire_RES, c->status.fire_RES_PEN),
                DMGTaken_calc(c->status.fire_DMG_Taken, c->status.skill_DMG_Taken),
                DMG_Mitigation_Multiplier(c->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
	return dmg;
}

float HimekoDamageCalc::SkillAdjacent_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.realAtk, mTable->getSkillSingleTrajectoryMultiplier() * SkillAdjacent_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.fire_DMG_Boost, c->status.skill_DMG_Boost),
                WeakMultiplier(c->status.weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.fire_RES, c->status.fire_RES_PEN),
                DMGTaken_calc(c->status.fire_DMG_Taken, c->status.skill_DMG_Taken),
                DMG_Mitigation_Multiplier(c->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
	return dmg;
}

float HimekoDamageCalc::Ult_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.realAtk, mTable->getUltTrajectoryMultiplier(), BaseDmg_Additive_calc(c, ctx, e, "ult")),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.fire_DMG_Boost, c->status.ult_DMG_Boost),
                WeakMultiplier(c->status.weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.realDef, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.fire_RES, c->status.fire_RES_PEN),
                DMGTaken_calc(c->status.fire_DMG_Taken, c->status.ult_DMG_Taken),
                DMG_Mitigation_Multiplier(c->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
	return dmg;
}

float HimekoDamageCalc::FollowUp_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.realAtk, mTable->getFollowUpTrajectoryMultiplier() * FollowUp_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.fire_DMG_Boost, c->status.fire_DMG_Boost),
                WeakMultiplier(c->status.weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.fire_RES, c->status.fire_RES_PEN),
                DMGTaken_calc(c->status.fire_DMG_Taken, c->status.follow_DMG_Taken),
                DMG_Mitigation_Multiplier(c->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
	return dmg;
}

float HimekoDamageCalc::Basic_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
			return mTable->getBasicTrajectoryMultiplier() * 0.40f;
		case 1:
			return mTable->getBasicTrajectoryMultiplier() * 0.60f;
		default:
			return 0.0f;
	}
}

float HimekoDamageCalc::Skill_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
		case 1:
			return mTable->getSkillSingleTrajectoryMultiplier() * 0.20f;
		case 2:
		case 3:
		case 4:
		case 5:
			return mTable->getSkillSingleTrajectoryMultiplier() * 0.05f;
		case 6:
			return mTable->getSkillSingleTrajectoryMultiplier() * 0.40f;
		
		default:
			return 0.0f;
	}
}

float HimekoDamageCalc::SkillAdjacent_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
		case 1:
			return mTable->getSkillAdjacentTrajectoryMultiplier() * 0.20f;
		case 2:
			return mTable->getSkillAdjacentTrajectoryMultiplier() * 0.60f;
		default:
			return 0.0f;
	}
}

float HimekoDamageCalc::FollowUp_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
		case 1:
		case 2:
			return mTable->getFollowUpTrajectoryMultiplier() * 0.20f;
		case 3:
			return mTable->getFollowUpTrajectoryMultiplier() * 0.40f;
		default:
			return 0.0f;
	}
}
