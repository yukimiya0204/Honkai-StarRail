#include "SilverWolfEnhancedDamageCalc.h"

SilverWolfEnhancedDamageCalc::SilverWolfEnhancedDamageCalc() {}
SilverWolfEnhancedDamageCalc::~SilverWolfEnhancedDamageCalc() {}

float SilverWolfEnhancedDamageCalc::Damage(Character& c, Enemy& e, AttackType type, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{

	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Ultimate: return Ult_DamageCalc(c, e, HitCount, isCrit, ctx);
		default: return 0.0f;
	}
}

float SilverWolfEnhancedDamageCalc::Basic_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}

float SilverWolfEnhancedDamageCalc::Ult_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}
