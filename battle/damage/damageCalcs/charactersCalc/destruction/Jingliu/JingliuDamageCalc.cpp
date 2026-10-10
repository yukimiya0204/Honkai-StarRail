#include "JingliuDamageCalc.h"

JingliuDamageCalc::JingliuDamageCalc() {}
JingliuDamageCalc::~JingliuDamageCalc() {}

float JingliuDamageCalc::Damage(Character*, Enemy*, AttackType type, int, bool, float parameter1, float parameter2, BattleContext&)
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
