#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/harmony/TingyunTables/TingyunTables.h"
//@class : TingyunDamageCalc : 停雲ダメージ計算
//
//@class : detail : 実装済み
// @@

class TingyunDamageCalc : public Calc {
public:
	TingyunDamageCalc();
	virtual ~TingyunDamageCalc();
	void SetTable(void* table) override;
	
	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2) override;
private:
	TingyunTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Additional1_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;

	float Basic_HitCount(int hitCount);
};
