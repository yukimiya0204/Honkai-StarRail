#include "SeeleDamageCalc.h"

SeeleDamageCalc::SeeleDamageCalc() {}
SeeleDamageCalc::~SeeleDamageCalc() {}

float SeeleDamageCalc::Damage(const Status& attacker, const Status& target, AttackType type, CharacterID, EnemyID, std::vector<BuffEntry>& buffs, int, bool isCrit, BattleContext&)
{
	Status trajectoryStatus = attacker;
	mTable.Inititalize(&trajectoryStatus);
	switch(type)
	{
		case Basic:
		case EnhancedBasic: return BasicDamageCalc(attacker, target, buffs, isCrit);
		case Skill:
		case EnhancedSkill: return SkillDamageCalc(attacker, target, buffs, isCrit);
		case Ultimate:
		case EnhancedUltimate: return UltDamageCalc(attacker, target, buffs, isCrit);
		default: return 0.0f;
	}
}

float SeeleDamageCalc::BasicDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Basic, attacker.RealAtk, mTable.Seele_BasicTrajectoryTable.Get(), buffs, isCrit);
}

float SeeleDamageCalc::SkillDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Skill, attacker.RealAtk, mTable.Seele_SkillTrajectoryTable.Get(), buffs, isCrit);
}

float SeeleDamageCalc::UltDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Ultimate, attacker.RealAtk, mTable.Seele_UltTrajectoryTable.Get(), buffs, isCrit);
}

float SeeleDamageCalc::CalculateDamage(const Status& attacker, const Status& target, AttackType type, int referStatus, float trajectory, std::vector<BuffEntry>& buffs, bool isCrit)
{
	float attackBoost = 0.0f;
	float damageTaken = 0.0f;
	if(type == Basic || type == EnhancedBasic) { attackBoost = attacker.Basic_DMG_Boost; damageTaken = target.Basic_DMG_Taken; }
	else if(type == Skill || type == EnhancedSkill) { attackBoost = attacker.Skill_DMG_Boost; damageTaken = target.Skill_DMG_Taken; }
	else { attackBoost = attacker.Ult_DMG_Boost; damageTaken = target.Ult_DMG_Taken; }
	return Damage_calc(BaseDmg_calc(referStatus, trajectory, 0.0f), DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
		DamageCoefficient_calc(attacker.Quantum_DMG_Boost, attackBoost), WeakMultiplier(attacker.Weaken),
		DamageCalc_defMultiplier(target.Level, attacker.Level, target.RealDef, 0.0f, attacker.def_Ignore),
		AttributeRes_calc(target.Quantum_RES, attacker.Quantum_RES_PEN), DMGTaken_calc(target.Quantum_DMG_Taken, damageTaken),
		DMG_Mitigation_Multiplier(buffs), BreakMulti_calc(target.Toughness), &target);
}
