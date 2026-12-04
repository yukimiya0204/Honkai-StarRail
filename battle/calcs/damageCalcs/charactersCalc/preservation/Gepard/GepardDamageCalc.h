#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/preservation/GepardTables/GepardTables.h"
//@class : GepardDamageCalc : ジェパードダメージ計算
//
//@class : detail : 実装済み
// @@


class GepardDamageCalc : public Calc {
public:
	GepardDamageCalc();
	virtual ~GepardDamageCalc();
	void SetTable(void* table) override;
	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2) override;

private:
	GepardTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Skill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Additional1_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;

	float Basic_HitCount(int hitCount);
	float Skill_HitCount(int hitCount);
	
};
