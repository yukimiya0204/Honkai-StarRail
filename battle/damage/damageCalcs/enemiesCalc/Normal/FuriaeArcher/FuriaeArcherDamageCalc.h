#pragma once

#include "../../../../DamageCalc.h"
#include "../../../../../../common/parameters/enemyParameters/Normal/furiaeArcher/FuriaeArcherTables.h"

class FuriaeArcherDamageCalc : public DamageCalc {
public:
	FuriaeArcherDamageCalc();
	~FuriaeArcherDamageCalc();

	FuriaeArcherTables mTable;

	float EnemyDamage(Character* c, Enemy* e, ActType type, int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
    float WeepingArrow(Character* c, Enemy* e, 
        int HitCount, 
        bool isCrit, BattleContext& ctx);
};
