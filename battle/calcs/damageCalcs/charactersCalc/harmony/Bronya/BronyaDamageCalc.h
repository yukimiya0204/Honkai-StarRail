#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/harmony/BronyaTables/BronyaTables.h"
//@class : BronyaDamageCalc : ブローニャダメージ計算
//
//@class : detail : 実装済み
// @@

	

class BronyaDamageCalc : public Calc {
public:
	BronyaDamageCalc();
	virtual ~BronyaDamageCalc();
	void SetTable(void* table) override;
	
	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2) override;
private:
	BronyaTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
};
