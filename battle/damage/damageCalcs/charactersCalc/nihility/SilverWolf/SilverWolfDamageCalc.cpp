#include "SilverWolfDamageCalc.h"

SilverWolfDamageCalc::SilverWolfDamageCalc() {}
SilverWolfDamageCalc::~SilverWolfDamageCalc() {}

float SilverWolfDamageCalc::Damage(Character& c, Enemy& e, 
	AttackType type, 
	int HitCount, bool isCrit, BattleContext& ctx)
{

	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Ultimate: return Ult_DamageCalc(c, e, HitCount, isCrit, ctx);
		default: return 0.0f;
	}
}

float SilverWolfDamageCalc::Basic_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}

float SilverWolfDamageCalc::Ult_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}
