#include "HimekoDamageCalc.h"

HimekoDamageCalc::HimekoDamageCalc() {}

HimekoDamageCalc::~HimekoDamageCalc() {}

float HimekoDamageCalc::Damage(
	const Status& attacker,
	const Status& target,
	AttackType type,
	CharacterID,
	EnemyID,
	std::vector<BuffEntry>& buffs,
	int HitCount,
	bool isCrit,
	BattleContext&)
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
			return SkillDamageCalc(attacker, target, buffs, HitCount, isCrit);
		case Ultimate:
		case EnhancedUltimate:
			return UltDamageCalc(attacker, target, buffs, isCrit);
		case FollowUp:
		case EnhancedFollowUp:
		case Additional:
		case EnhancedAdditional:
			return AdditionalDamageCalc(attacker, target, buffs, isCrit);
		default:
			return 0.0f;
	}
}

float HimekoDamageCalc::BasicDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Basic, attacker.RealAtk, mTable.Himeko_BasicTrajectoryTable.Get(), buffs, isCrit);
}

float HimekoDamageCalc::SkillDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, int HitCount, bool isCrit)
{
	const float trajectory = HitCount > 1
		? mTable.Himeko_SkillMultiTrajectoryTable.Get()
		: mTable.Himeko_SkillSingleTrajectoryTable.Get();
	return CalculateDamage(attacker, target, Skill, attacker.RealAtk, trajectory, buffs, isCrit);
}

float HimekoDamageCalc::UltDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Ultimate, attacker.RealAtk, mTable.Himeko_UltTrajectoryTable.Get(), buffs, isCrit);
}

float HimekoDamageCalc::AdditionalDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit)
{
	return CalculateDamage(attacker, target, Additional, attacker.RealAtk, mTable.Himeko_GiftTrajectoryTable.Get(), buffs, isCrit);
}

float HimekoDamageCalc::CalculateDamage(const Status& attacker, const Status& target, AttackType type, int referStatus, float trajectory, std::vector<BuffEntry>& buffs, bool isCrit)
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
		case Ultimate:
		case EnhancedUltimate:
			attackBoost = attacker.Ult_DMG_Boost;
			damageTaken = target.Ult_DMG_Taken;
			break;
		case FollowUp:
		case EnhancedFollowUp:
			attackBoost = attacker.Follow_DMG_Boost;
			damageTaken = target.Follow_DMG_Taken;
			break;
		case Additional:
		case EnhancedAdditional:
			attackBoost = attacker.Additional_DMG_Boost;
			damageTaken = target.Additional_DMG_Taken;
			break;
		default:
			break;
	}

	return Damage_calc(
		BaseDmg_calc(referStatus, trajectory, 0.0f),
		DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
		DamageCoefficient_calc(attacker.Fire_DMG_Boost, attackBoost),
		WeakMultiplier(attacker.Weaken),
		DamageCalc_defMultiplier(target.Level, attacker.Level, target.RealDef, 0.0f, attacker.def_Ignore),
		AttributeRes_calc(target.Fire_RES, attacker.Fire_RES_PEN),
		DMGTaken_calc(target.Fire_DMG_Taken, damageTaken),
		DMG_Mitigation_Multiplier(buffs),
		BreakMulti_calc(target.Toughness),
		&target);
}
