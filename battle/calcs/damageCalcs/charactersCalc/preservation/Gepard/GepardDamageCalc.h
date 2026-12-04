#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/preservation/GepardTables/GepardTables.h"
//@class : GepardDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : Damage
// @func : Basic_DamageCalc
// @func : Skill_DamageCalc
// @func : Additional1_DamageCalc
// @func : Basic_HitCount
// @func : Skill_HitCount

class GepardDamageCalc : public Calc {
public:
	GepardDamageCalc();
	virtual ~GepardDamageCalc();
	void SetTable(void* table) override;
	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

private:
	GepardTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Skill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Additional1_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

	float Basic_HitCount(int hitCount);
	float Skill_HitCount(int hitCount);
	
};
