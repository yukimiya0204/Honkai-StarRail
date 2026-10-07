#include "HimekoDamageCalc.h"

HimekoDamageCalc::HimekoDamageCalc() {}

HimekoDamageCalc::~HimekoDamageCalc() {}

float HimekoDamageCalc::Damage(
	Character& c,
	Enemy& e,
	AttackType type,
	int HitCount,
	bool isCrit,
	BattleContext& ctx)
{
	Status trajectoryStatus = c.status;
	mTable.Inititalize(&trajectoryStatus);

	switch(type)
	{
		case Basic:
		case EnhancedBasic:
			return Basic_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Skill:
		case EnhancedSkill:
			return Skill_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Ultimate:
		case EnhancedUltimate:
			return Ult_DamageCalc(c, e, HitCount, isCrit, ctx);
		case FollowUp:
		case EnhancedFollowUp:
		case Additional:
		case EnhancedAdditional:
			return FollowUp_DamageCalc(c, e, HitCount, isCrit, ctx);
		default:
			return 0.0f;
	}
}

float HimekoDamageCalc::Basic_DamageCalc(Character& c, Enemy& e,
	int HitCount,
	bool isCrit, BattleContext& ctx)
{
	
}

float HimekoDamageCalc::Skill_DamageCalc(Character& c, Enemy& e,
	int HitCount,
	bool isCrit, BattleContext& ctx)
{
	
}

float HimekoDamageCalc::SkillAdjacent_DamageCalc(Character& c, Enemy& e,
	int HitCount,
	bool isCrit, BattleContext& ctx)
{
	
}

float HimekoDamageCalc::Ult_DamageCalc(Character& c, Enemy& e,
	int HitCount,
	bool isCrit, BattleContext& ctx)
{
	
}

float HimekoDamageCalc::FollowUp_DamageCalc(Character& c, Enemy& e,
	int HitCount,
	bool isCrit, BattleContext& ctx)
{
	
}
