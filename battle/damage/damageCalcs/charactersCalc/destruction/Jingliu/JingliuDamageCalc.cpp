#include "JingliuDamageCalc.h"

JingliuDamageCalc::JingliuDamageCalc() {}
JingliuDamageCalc::~JingliuDamageCalc() {}

float JingliuDamageCalc::Damage(const Status&, const Status&, AttackType type, CharacterID, CharacterID, std::vector<BuffEntry>&, int, bool, BattleContext&)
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
