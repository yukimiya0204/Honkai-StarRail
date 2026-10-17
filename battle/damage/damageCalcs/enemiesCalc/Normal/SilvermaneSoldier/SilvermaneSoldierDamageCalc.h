#pragma once

#include "../../../../DamageCalc.h"
#include "../../../../../../common/parameters/enemyParameters/Normal/silvermaneSoldier/SilvermaneSoldierTables.h"

class SilvermaneSoldierDamageCalc : public DamageCalc {
public:
	SilvermaneSoldierDamageCalc();
	~SilvermaneSoldierDamageCalc();

	SilvermaneSoldierTables mTable;

	float EnemyDamage(Character* c, Enemy* e, ActType type, int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float act(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx);
};
