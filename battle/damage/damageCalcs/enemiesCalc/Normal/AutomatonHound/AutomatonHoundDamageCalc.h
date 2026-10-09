#pragma once

#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/enemyStatusTables/Normal/automatonHound/AutomatonHoundTables.h"

class AutomatonHoundDamageCalc : public DamageCalc {
public:
	AutomatonHoundDamageCalc();
	~AutomatonHoundDamageCalc();

	float EnemyDamage(Character* c, Enemy* e, ActType type, int HitCount,
		bool isCrit, BattleContext& ctx) override;
private:
	float VerticalStrike(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx);
    AutomatonHoundTables mTable;
};
