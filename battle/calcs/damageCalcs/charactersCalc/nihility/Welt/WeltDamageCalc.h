#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/nihility/WeltTables/WeltTables.h"
//@class : WeltDamageCalc : ヴェルトダメージ計算
//
//@class : detail : 実装済み	
// @@


class WeltDamageCalc : public Calc {
public:
	WeltDamageCalc();
	virtual ~WeltDamageCalc();
	void SetTable(void* table) override;
	
	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2) override;
private:
	WeltTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Skill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Ult_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Additional1_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Additional2_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Additional3_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;

	float Ult_HitCount(int hitCount);

	float additional2MultiplierForBasic = 0.80f;
    float additional2MultiplierForSkill = 1.20f;
};
