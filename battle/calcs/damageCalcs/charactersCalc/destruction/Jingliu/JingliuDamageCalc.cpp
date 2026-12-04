#include "JingliuDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"
#include "../../../../../BattleContext.h"

JingliuDamageCalc::JingliuDamageCalc() {}
JingliuDamageCalc::~JingliuDamageCalc() {}

float JingliuDamageCalc::Damage(Character*, Enemy*, AttackType type, int, bool, float parameter1, float parameter2)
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
		case Additional1:
		case Additional2:
		default:
			return 0.0f;
	}
}
