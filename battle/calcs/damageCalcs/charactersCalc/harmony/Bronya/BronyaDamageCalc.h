#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/harmony/BronyaTables/BronyaTables.h"
//@class : BronyaDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : Damage
// @func : Basic_DamageCalc

class BronyaDamageCalc : public Calc {
public:
	BronyaDamageCalc();
	virtual ~BronyaDamageCalc();
	void SetTable(void* table) override;
	
	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
	BronyaTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
};
