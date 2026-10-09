#pragma once

#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/enemyStatusTables/Normal/silvermaneCannoneer/SilvermaneCannoneerTables.h"

class SilvermaneCannoneerDamageCalc : public DamageCalc {
public:
	SilvermaneCannoneerDamageCalc();
	~SilvermaneCannoneerDamageCalc();

	SilvermaneCannoneerTables mTable;

	float EnemyDamage(Character* c, Enemy* e, ActType type, int HitCount,
		bool isCrit, BattleContext& ctx) override;
};
