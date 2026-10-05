#include "BronyaDamageCalc.h"

BronyaDamageCalc::BronyaDamageCalc() {}
BronyaDamageCalc::~BronyaDamageCalc() {}

float BronyaDamageCalc::Damage(const Status& attacker, const Status& target, AttackType type, CharacterID, EnemyID, std::vector<BuffEntry>& buffs, int, bool isCrit, BattleContext&)
{
	Status trajectoryStatus = attacker;
	mTable.Inititalize(&trajectoryStatus);
	switch(type)
	{
		case Basic:
		case EnhancedBasic:
			return BasicDamageCalc(attacker, target, buffs, isCrit);
		default:
			return 0.0f;
	}
}

float BronyaDamageCalc::BasicDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Basic, attacker.RealAtk, mTable.Bronya_BasicTrajectoryTable.Get(), buffs, isCrit);
}

float BronyaDamageCalc::CalculateDamage(const Status& attacker, const Status& target, AttackType type, int referStatus, float trajectory, std::vector<BuffEntry>& buffs, bool isCrit)
{
	const float attackBoost = type == Basic || type == EnhancedBasic ? attacker.Basic_DMG_Boost : 0.0f;
	const float damageTaken = type == Basic || type == EnhancedBasic ? target.Basic_DMG_Taken : 0.0f;
	return Damage_calc(BaseDmg_calc(referStatus, trajectory, 0.0f), DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
		DamageCoefficient_calc(attacker.Wind_DMG_Boost, attackBoost), WeakMultiplier(attacker.Weaken),
		DamageCalc_defMultiplier(target.Level, attacker.Level, target.RealDef, 0.0f, attacker.def_Ignore),
		AttributeRes_calc(target.Wind_RES, attacker.Wind_RES_PEN), DMGTaken_calc(target.Wind_DMG_Taken, damageTaken),
		DMG_Mitigation_Multiplier(buffs), BreakMulti_calc(target.Toughness), &target);
}
