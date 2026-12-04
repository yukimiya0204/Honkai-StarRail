#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/nihility/SilverWolfTables/SilverWolfTables.h"
//@class : SilverWolfDamageCalc : 銀狼ダメージ計算
//
//@class : detail : 実装済み
// @@
	

class SilverWolfDamageCalc : public Calc {
public:
	SilverWolfDamageCalc();
	virtual ~SilverWolfDamageCalc();
	void SetTable(void* table) override;
	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2) override;
private:
	SilverWolfTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Skill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Ult_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Basic_HitCount(int hitCount);
};
