#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/hunt/SeeleTables/SeeleTables.h"
//@class : SeeleDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : Damage
// @func : Basic_DamageCalc
// @func : Skill_DamageCalc
// @func : Ult_DamageCalc
// @func : Basic_HitCount
// @func : Skill_HitCount

class SeeleDamageCalc : public Calc {
public:
	SeeleDamageCalc();
	virtual ~SeeleDamageCalc();
	void SetTable(void* table) override;
	

	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
	SeeleTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Skill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Ult_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

	float Basic_HitCount(int hitCount);
	float Skill_HitCount(int hitCount);
};
