#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/nihility/WeltTables/WeltTables.h"
//@class : WeltDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : Damage
// @func : Basic_DamageCalc
// @func : Skill_DamageCalc
// @func : Ult_DamageCalc
// @func : Additional1_DamageCalc
// @func : Additional2_DamageCalc
// @func : Additional3_DamageCalc
// @func : Ult_HitCount

class WeltDamageCalc : public Calc {
public:
	WeltDamageCalc();
	virtual ~WeltDamageCalc();
	void SetTable(void* table) override;
	
	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
	WeltTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Skill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Ult_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Additional1_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Additional2_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Additional3_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

	float Ult_HitCount(int hitCount);

	float additional2MultiplierForBasic = 0.80f;
    float additional2MultiplierForSkill = 1.20f;
};
