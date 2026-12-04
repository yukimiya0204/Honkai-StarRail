#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/hunt/SeeleTables/SeeleTables.h"
//@class : SeeleDamageCalc : ゼーレダメージ計算
//
//@class : detail : 実装済み
// @@


class SeeleDamageCalc : public Calc {
public:
	SeeleDamageCalc();
	virtual ~SeeleDamageCalc();
	void SetTable(void* table) override;
	

	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2) override;
private:
	SeeleTables* mTable;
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
	float Skill_HitCount(int hitCount);
};
