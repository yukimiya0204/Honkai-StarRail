#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/destruction/ClaraTables/ClaraTables.h"

class ClaraDamageCalc : public Calc {
public:
	ClaraDamageCalc();
	virtual ~ClaraDamageCalc();
	void SetTable(void* table) override;
	float Damage(Character* c, Enemy* e,
		AttackType type, int HitCount, 
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
	ClaraTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Skill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float EnhancedSkill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float FollowUp_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float EnhancedFollowUp_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float EnhancedFollowUpAdjacent_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

	float Skill_HitCount(int hitCount);

	float counterAdjacent = 0.0f;
};