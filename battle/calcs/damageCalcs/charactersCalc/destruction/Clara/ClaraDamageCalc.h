#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/destruction/ClaraTables/ClaraTables.h"
//@class : ClaraDamageCalc : クラーラダメージ計算
//
//@class : detail : 実装済み
// @@


class ClaraDamageCalc : public Calc {
public:
	ClaraDamageCalc();
	virtual ~ClaraDamageCalc();
	void SetTable(void* table) override;
	float Damage(Character* c, Enemy* e,
		AttackType type, int HitCount, 
		bool isCrit, float parameter1, float parameter2) override;
private:
	ClaraTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Skill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float EnhancedSkill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float FollowUp_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float EnhancedFollowUp_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float EnhancedFollowUpAdjacent_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;

	float Skill_HitCount(int hitCount);

	float counterAdjacent = 0.0f;
};