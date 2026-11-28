#include "SeeleDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

SeeleDamageCalc::SeeleDamageCalc() {}
SeeleDamageCalc::~SeeleDamageCalc() {}

void SeeleDamageCalc::SetTable(void* table)
{
    mTable = static_cast<SeeleTables*>(table);
}

float SeeleDamageCalc::Damage(Character* c, Enemy* e, AttackType type, 
	 int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Skill: return Skill_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case EnhancedSkill: return EnhancedSkill_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Ultimate: return Ult_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case FollowUp: return FollowUp_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		default: return 0.0f;
	}
}

float SeeleDamageCalc::Basic_DamageCalc(Character* c, Enemy* e, 
	int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.realAtk, Basic_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.quantum_DMG_Boost, c->status.basic_DMG_Boost),
                WeakMultiplier(c->status.weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.quantum_RES, c->status.quantum_RES_PEN),
                DMGTaken_calc(c->status.quantum_DMG_Taken, c->status.basic_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
    return dmg;
}

float SeeleDamageCalc::Skill_DamageCalc(Character* c, Enemy* e, int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.realAtk, Skill_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.quantum_DMG_Boost, c->status.skill_DMG_Boost),
                WeakMultiplier(c->status.weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.quantum_RES, c->status.quantum_RES_PEN),
                DMGTaken_calc(c->status.quantum_DMG_Taken, c->status.skill_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
    return dmg;
}

float SeeleDamageCalc::Ult_DamageCalc(Character* c, Enemy* e, 
	int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.realAtk, mTable->getUltTrajectoryMultiplier(), BaseDmg_Additive_calc(c, ctx, e, "ult")),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.quantum_DMG_Boost, c->status.ult_DMG_Boost),
                WeakMultiplier(c->status.weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.quantum_RES, c->status.quantum_RES_PEN),
                DMGTaken_calc(c->status.quantum_DMG_Taken, c->status.ult_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
    return dmg;
}


float SeeleDamageCalc::Basic_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
			return mTable->getBasicTrajectoryMultiplier() * 0.30f;
		case 1:
			return mTable->getBasicTrajectoryMultiplier() * 0.70f;
		default:
			return 0.0f;
	}
}

float SeeleDamageCalc::Skill_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
			return mTable->getSkillTrajectoryMultiplier() * 0.20f;
		case 1:
		case 2:
			return mTable->getSkillTrajectoryMultiplier() * 0.10f;
		case 3:
			return mTable->getSkillTrajectoryMultiplier() * 0.60f;
		default:
			return 0.0f;
	}
}
