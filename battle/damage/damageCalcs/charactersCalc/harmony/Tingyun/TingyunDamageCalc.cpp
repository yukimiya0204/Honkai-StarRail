#include "TingyunDamageCalc.h"

TingyunDamageCalc::TingyunDamageCalc() {}
TingyunDamageCalc::~TingyunDamageCalc() {}

float TingyunDamageCalc::Damage(Character& c, Enemy& e, AttackType type,
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{

	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Additional: return Additional_DamageCalc(c, e, HitCount, isCrit, ctx);
		default: return 0.0f;
	}
}

float TingyunDamageCalc::Basic_DamageCalc(Character& c, Enemy& e,
	int HitCount,
	bool isCrit, BattleContext& ctx)
{

}


float TingyunDamageCalc::Additional_DamageCalc(Character& c, Enemy& e,
	int HitCount,
	bool isCrit, BattleContext& ctx)
{
}
