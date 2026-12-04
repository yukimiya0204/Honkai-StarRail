#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/harmony/TingyunTables/TingyunTables.h"
//@class : TingyunDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : Damage
// @func : Basic_DamageCalc
// @func : Additional1_DamageCalc
// @func : Basic_HitCount

class TingyunDamageCalc : public Calc {
public:
	TingyunDamageCalc();
	virtual ~TingyunDamageCalc();
	void SetTable(void* table) override;
	
	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
	TingyunTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Additional1_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

	float Basic_HitCount(int hitCount);
};
