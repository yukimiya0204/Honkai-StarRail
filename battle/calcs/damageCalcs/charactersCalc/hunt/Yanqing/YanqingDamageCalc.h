#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/hunt/YanqingTables/YanqingTables.h"
//@class : YanqingDamageCalc : 彦卿ダメージ計算
//
//@class : detail : 実装済み
// @@


class YanqingDamageCalc : public Calc {
public:
	YanqingDamageCalc();
	virtual ~YanqingDamageCalc();
	void SetTable(void* table) override;
	
	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2) override;
private:
	YanqingTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Skill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Ult_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float FollowUp_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	float Additional1_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2) override;
	
	float Basic_HitCount(int hitCount);
	float Skill_HitCount(int hitCount);
};
