#include "BronyaDamageCalc.h"

BronyaDamageCalc::BronyaDamageCalc() {}
BronyaDamageCalc::~BronyaDamageCalc() {}

float BronyaDamageCalc::Damage(Character& c, Enemy& e, AttackType type,
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{

	switch(type)
	{
		case Basic:
		case EnhancedBasic:
			return Basic_DamageCalc(c, e, HitCount, isCrit, ctx);
		default:
			return 0.0f;
	}
}

float BronyaDamageCalc::Basic_DamageCalc(Character& c, Enemy& e,
	int HitCount,
	bool isCrit, BattleContext& ctx)
{
	
}

float BronyaDamageCalc::Additional_DamageCalc(Character& c, Enemy& e,
	int HitCount,
	bool isCrit, BattleContext& ctx)
{
	
}
