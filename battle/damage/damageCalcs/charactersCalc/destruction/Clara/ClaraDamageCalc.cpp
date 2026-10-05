#include "ClaraDamageCalc.h"

ClaraDamageCalc::ClaraDamageCalc() {}
ClaraDamageCalc::~ClaraDamageCalc() {}

float ClaraDamageCalc::Damage(const Status& attacker, const Status& target, AttackType type, CharacterID, EnemyID, std::vector<BuffEntry>& buffs, int, bool isCrit, BattleContext&)
{
	Status trajectoryStatus = attacker;
	mTable.Inititalize(&trajectoryStatus);
	switch(type)
	{
		case Basic:
		case EnhancedBasic: return BasicDamageCalc(attacker, target, buffs, isCrit);
		case Skill:
		case EnhancedSkill: return SkillDamageCalc(attacker, target, buffs, isCrit);
		case FollowUp:
		case EnhancedFollowUp: return FollowUpDamageCalc(attacker, target, buffs, isCrit);
		default: return 0.0f;
	}
}

float ClaraDamageCalc::BasicDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Basic, attacker.RealAtk, mTable.Clara_BasicTrajectoryTable.Get(), buffs, isCrit);
}

float ClaraDamageCalc::SkillDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Skill, attacker.RealAtk, mTable.Clara_SkillTrajectoryTable.Get(), buffs, isCrit);
}

float ClaraDamageCalc::FollowUpDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	const float trajectory = mTable.Clara_GiftTrajectoryTable.Get() + mTable.Clara_UltSvargTrajectoryTable.Get();
	return CalculateDamage(attacker, target, FollowUp, attacker.RealAtk, trajectory, buffs, isCrit);
}

float ClaraDamageCalc::CalculateDamage(const Status& attacker, const Status& target, AttackType type, int referStatus, float trajectory, std::vector<BuffEntry>& buffs, bool isCrit)
{
	const bool basic = type == Basic || type == EnhancedBasic;
	const float attackBoost = basic ? attacker.Basic_DMG_Boost : (type == Skill || type == EnhancedSkill ? attacker.Skill_DMG_Boost : attacker.Follow_DMG_Boost);
	const float damageTaken = basic ? target.Basic_DMG_Taken : (type == Skill || type == EnhancedSkill ? target.Skill_DMG_Taken : target.Follow_DMG_Taken);
	return Damage_calc(BaseDmg_calc(referStatus, trajectory, 0.0f), DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
		DamageCoefficient_calc(attacker.Physical_DMG_Boost, attackBoost), WeakMultiplier(attacker.Weaken),
		DamageCalc_defMultiplier(target.Level, attacker.Level, target.RealDef, 0.0f, attacker.def_Ignore),
		AttributeRes_calc(target.Physical_RES, attacker.Physical_RES_PEN), DMGTaken_calc(target.Physical_DMG_Taken, damageTaken),
		DMG_Mitigation_Multiplier(buffs), BreakMulti_calc(target.Toughness), &target);
}
