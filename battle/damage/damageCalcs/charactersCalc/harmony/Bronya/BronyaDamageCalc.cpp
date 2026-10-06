#include "BronyaDamageCalc.h"

BronyaDamageCalc::BronyaDamageCalc() {}
BronyaDamageCalc::~BronyaDamageCalc() {}

float BronyaDamageCalc::Damage(const Status& attacker, const Status& target, AttackType type, CharacterID, EnemyID, std::vector<BuffEntry>& buffs, int, bool isCrit, BattleContext&)
{
	Status trajectoryStatus = attacker;
	mTable.Inititalize(&trajectoryStatus);
	switch(type)
	{
		case Basic:
		case EnhancedBasic:
			return BasicDamageCalc(attacker, target, buffs, isCrit);
		default:
			return 0.0f;
	}
}

