#include "LuochaDamageCalc.h"

LuochaDamageCalc::LuochaDamageCalc() {}
LuochaDamageCalc::~LuochaDamageCalc() {}

float LuochaDamageCalc::Damage(const Character& c, const Enemy& e, AttackType type, int HitCount, bool isCrit, BattleContext& ctx)
{
	switch(type)
	{
		case Basic:
		case EnhancedBasic:
		case Skill:
		case EnhancedSkill:
		case Ultimate:
		case EnhancedUltimate:
		case FollowUp:
		case EnhancedFollowUp:
		case Additional:
		case EnhancedAdditional:
		default:
			return 0.0f;
	}
}
