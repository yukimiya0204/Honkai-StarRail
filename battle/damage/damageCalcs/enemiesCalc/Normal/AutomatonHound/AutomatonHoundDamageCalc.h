#pragma once

#include "../../../../DamageCalc.h"
#include "../../../../../../common/parameters/enemyParameters/Normal/automatonHound/AutomatonHoundTables.h"

class AutomatonHoundDamageCalc : public DamageCalc {
public:
	AutomatonHoundDamageCalc();
	~AutomatonHoundDamageCalc();

	float EnemyDamage(Character* c, Enemy* e, ActType type, int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
	float VerticalStrike(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx);
    AutomatonHoundTables mTable;
};
