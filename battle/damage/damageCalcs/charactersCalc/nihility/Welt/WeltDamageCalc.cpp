#include "WeltDamageCalc.h"

WeltDamageCalc::WeltDamageCalc() {}
WeltDamageCalc::~WeltDamageCalc() {}

float WeltDamageCalc::Damage(Character& c, Enemy& e, AttackType type, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{

	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Skill: return Skill_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Ultimate: return Ult_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Additional: return Additional_DamageCalc(c, e, HitCount, isCrit, ctx);
		default: return 0.0f;
	}
}

float WeltDamageCalc::Basic_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}

float WeltDamageCalc::Skill_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}

float WeltDamageCalc::Ult_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}

float WeltDamageCalc::Additional_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}

