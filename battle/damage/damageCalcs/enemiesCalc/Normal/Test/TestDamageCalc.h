#pragma once

#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/enemyStatusTables/Normal/test/TestTables.h"

class TestDamageCalc : public DamageCalc {
public:
	TestDamageCalc();
	~TestDamageCalc();

	TestTables mTable;

	float EnemyDamage(Character* c, Enemy* e, ActType type, int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
};
