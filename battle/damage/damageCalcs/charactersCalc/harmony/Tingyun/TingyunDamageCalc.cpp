#include "TingyunDamageCalc.h"

TingyunDamageCalc::TingyunDamageCalc() {}
TingyunDamageCalc::~TingyunDamageCalc() {}

float TingyunDamageCalc::Damage(const Status& attacker, const Status& target, AttackType type, CharacterID, EnemyID, std::vector<BuffEntry>& buffs, int, bool isCrit, BattleContext&)
{
	Status trajectoryStatus = attacker;
	mTable.Inititalize(&trajectoryStatus);
	switch(type)
	{
		case Basic:
		case EnhancedBasic: return BasicDamageCalc(attacker, target, buffs, isCrit);
		case Skill:
		case EnhancedSkill: return SkillDamageCalc(attacker, target, buffs, isCrit);
		case Additional:
		case EnhancedAdditional:
		case FollowUp:
		case EnhancedFollowUp: return AdditionalDamageCalc(attacker, target, buffs, isCrit);
		default: return 0.0f;
	}
}

float TingyunDamageCalc::BasicDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Basic, attacker.RealAtk, mTable.Tingyun_BasicTrajectoryTable.Get(), buffs, isCrit);
}

float TingyunDamageCalc::SkillDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Skill, attacker.RealAtk, mTable.Tingyun_SkillAttackTrajectoryTable.Get(), buffs, isCrit);
}

float TingyunDamageCalc::AdditionalDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Additional, attacker.RealAtk, mTable.Tingyun_GiftTrajectoryTable.Get(), buffs, isCrit);
}

float TingyunDamageCalc::CalculateDamage(const Status& attacker, const Status& target, AttackType type, int referStatus, float trajectory, std::vector<BuffEntry>& buffs, bool isCrit)
{
	float attackBoost = 0.0f;
	float damageTaken = 0.0f;
	if(type == Basic || type == EnhancedBasic) { attackBoost = attacker.Basic_DMG_Boost; damageTaken = target.Basic_DMG_Taken; }
	else if(type == Skill || type == EnhancedSkill) { attackBoost = attacker.Skill_DMG_Boost; damageTaken = target.Skill_DMG_Taken; }
	else { attackBoost = attacker.Additional_DMG_Boost; damageTaken = target.Additional_DMG_Taken; }
	return Damage_calc(BaseDmg_calc(referStatus, trajectory, 0.0f), DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
		DamageCoefficient_calc(attacker.Lightning_DMG_Boost, attackBoost), WeakMultiplier(attacker.Weaken),
		DamageCalc_defMultiplier(target.Level, attacker.Level, target.RealDef, 0.0f, attacker.def_Ignore),
		AttributeRes_calc(target.Lightning_RES, attacker.Lightning_RES_PEN), DMGTaken_calc(target.Lightning_DMG_Taken, damageTaken),
		DMG_Mitigation_Multiplier(buffs), BreakMulti_calc(target.Toughness), &target);
}
