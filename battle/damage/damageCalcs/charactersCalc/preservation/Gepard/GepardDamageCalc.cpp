#include "GepardDamageCalc.h"

GepardDamageCalc::GepardDamageCalc() {}

GepardDamageCalc::~GepardDamageCalc() {}

float GepardDamageCalc::Damage(const Status& attacker, const Status& target, AttackType type, CharacterID, EnemyID, std::vector<BuffEntry>& buffs, int, bool isCrit, BattleContext&)
{
	Status trajectoryStatus = attacker;
	mTable.Inititalize(&trajectoryStatus);
	switch(type)
	{
		case Basic:
		case EnhancedBasic:
			return BasicDamageCalc(attacker, target, buffs, isCrit);
		case Skill:
		case EnhancedSkill:
			return SkillDamageCalc(attacker, target, buffs, isCrit);
		default:
			return 0.0f;
	}
}

float GepardDamageCalc::BasicDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Basic, attacker.RealAtk, mTable.Gepard_BasicTrajectoryTable.Get(), buffs, isCrit);
}

float GepardDamageCalc::SkillDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Skill, attacker.RealAtk, mTable.Gepard_SkillTrajectoryTable.Get(), buffs, isCrit);
}

float GepardDamageCalc::CalculateDamage(const Status& attacker, const Status& target, AttackType type, int referStatus, float trajectory, std::vector<BuffEntry>& buffs, bool isCrit)
{
	float attackBoost = 0.0f;
	float damageTaken = 0.0f;
	switch(type)
	{
		case Basic:
		case EnhancedBasic:
			attackBoost = attacker.Basic_DMG_Boost;
			damageTaken = target.Basic_DMG_Taken;
			break;
		case Skill:
		case EnhancedSkill:
			attackBoost = attacker.Skill_DMG_Boost;
			damageTaken = target.Skill_DMG_Taken;
			break;
		default:
			break;
	}
	return Damage_calc(
		BaseDmg_calc(referStatus, trajectory, 0.0f),
		DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
		DamageCoefficient_calc(attacker.Ice_DMG_Boost, attackBoost),
		WeakMultiplier(attacker.Weaken),
		DamageCalc_defMultiplier(target.Level, attacker.Level, target.RealDef, 0.0f, attacker.def_Ignore),
		AttributeRes_calc(target.Ice_RES, attacker.Ice_RES_PEN),
		DMGTaken_calc(target.Ice_DMG_Taken, damageTaken),
		DMG_Mitigation_Multiplier(buffs),
		BreakMulti_calc(target.Toughness),
		&target);
}
