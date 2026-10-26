#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/nihility/SilverWolfTables/SilverWolfTables.h"

class SilverWolfDamageCalc : public Calc {
public:
	SilverWolfDamageCalc();
	virtual ~SilverWolfDamageCalc();
	void SetTable(void* table) override;
	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
	SilverWolfTables* mTable;
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Skill_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Ult_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float Basic_HitCount(int hitCount);
};
