#pragma once

#include "../../../../DamageCalc.h"
#include "../../../../../../common/parameters/enemyParameters/Normal/silvermaneGunner/SilvermaneGunnerTables.h"

class SilvermaneGunnerDamageCalc : public DamageCalc {
public:
	SilvermaneGunnerDamageCalc();
	~SilvermaneGunnerDamageCalc();

	SilvermaneGunnerTables mTable;

	float EnemyDamage(Character* c, Enemy* e, ActType type, int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
	float Piercing_Grenade(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx);
};
