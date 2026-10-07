#include "GepardDamageCalc.h"

GepardDamageCalc::GepardDamageCalc() {}

GepardDamageCalc::~GepardDamageCalc() {}

float GepardDamageCalc::Damage(Character& c, Enemy& e, AttackType type, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{

	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Skill: return Skill_DamageCalc(c, e, HitCount, isCrit, ctx);
		default:
			return 0.0f;
	}
}

float GepardDamageCalc::Basic_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}

float GepardDamageCalc::Skill_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}

