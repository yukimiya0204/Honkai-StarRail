#include "LuochaDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"
#include "../../../../../BattleContext.h"

LuochaDamageCalc::LuochaDamageCalc() {}
LuochaDamageCalc::~LuochaDamageCalc() {}

float LuochaDamageCalc::Damage(Character* c, Enemy* e, AttackType type, int HitCount, bool isCrit, float parameter1, float parameter2)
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
