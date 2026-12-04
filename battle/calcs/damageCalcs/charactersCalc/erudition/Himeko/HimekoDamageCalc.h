#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/erudition/HimekoTables/HimekoTables.h"
//@class : HimekoDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : Damage
// @func : Basic_DamageCalc
// @func : Skill_DamageCalc
// @func : SkillAdjacent_DamageCalc
// @func : Ult_DamageCalc
// @func : FollowUp_DamageCalc
// @func : Basic_HitCount
// @func : Skill_HitCount
// @func : SkillAdjacent_HitCount
// @func : FollowUp_HitCount

class HimekoDamageCalc : public Calc {
public:
	HimekoDamageCalc();
	virtual ~HimekoDamageCalc();
	void SetTable(void* table) override;

	

	float Damage(
		Character* c,
		Enemy* e,
		AttackType type,
		int HitCount,
		bool isCrit, float parameter1, float parameter2,
		BattleContext& ctx) override;

private:
	HimekoTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Skill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float SkillAdjacent_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Ult_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float FollowUp_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

	float Basic_HitCount(int hitCount);
	float Skill_HitCount(int hitCount);
	float SkillAdjacent_HitCount(int hitCount);
	float FollowUp_HitCount(int hitCount);
};
