#include "KafkaDamageCalc.h"

KafkaDamageCalc::KafkaDamageCalc() {}
KafkaDamageCalc::~KafkaDamageCalc() {}

float KafkaDamageCalc::Damage(Character& c, Enemy& e, AttackType type, 
	int HitCount, bool isCrit, BattleContext& ctx)
{

	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Skill: return Skill_DamageCalc(c, e, HitCount, isCrit, ctx);
		case Ultimate: return Ult_DamageCalc(c, e, HitCount, isCrit, ctx);
		case FollowUp: return FollowUp_DamageCalc(c, e, HitCount, isCrit, ctx);
		default: return 0.0f;
	}
}

float KafkaDamageCalc::Basic_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}

float KafkaDamageCalc::Skill_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}

float KafkaDamageCalc::Ult_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}

float KafkaDamageCalc::FollowUp_DamageCalc(Character& c, Enemy& e, 
	int HitCount, 
	bool isCrit, BattleContext& ctx)
{
}

