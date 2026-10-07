#include "SeeleDamageCalc.h"

SeeleDamageCalc::SeeleDamageCalc() {}
SeeleDamageCalc::~SeeleDamageCalc() {}

float SeeleDamageCalc::Damage(Character& c, Enemy& e, AttackType type, 
	 int HitCount, bool isCrit, BattleContext& ctx)
{
	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Skill: return Skill_DamageCalc(c, e, HitCount, isCrit, ctx);
		case EnhancedSkill: return EnhancedSkill_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Ultimate: return Ult_DamageCalc(c, e, HitCount, isCrit, ctx);
		case FollowUp: return FollowUp_DamageCalc(c, e, HitCount, isCrit, ctx);
		default: return 0.0f;
	}
}

float SeeleDamageCalc::Basic_DamageCalc(Character& c, Enemy& e, 
	int HitCount, bool isCrit, BattleContext& ctx)
{
	
}

float SeeleDamageCalc::Skill_DamageCalc(Character& c, Enemy& e, int HitCount, bool isCrit, BattleContext& ctx)
{
	
}

float SeeleDamageCalc::Ult_DamageCalc(Character& c, Enemy& e, 
	int HitCount, bool isCrit, BattleContext& ctx)
{
	
}

float SeeleDamageCalc::EnhancedSkill_DamageCalc(Character& c, Enemy& e,
	int HitCount, bool isCrit, BattleContext& ctx)
{
	
}

float SeeleDamageCalc::FollowUp_DamageCalc(Character& c, Enemy& e,
	int HitCount, bool isCrit, BattleContext& ctx)
{

}
