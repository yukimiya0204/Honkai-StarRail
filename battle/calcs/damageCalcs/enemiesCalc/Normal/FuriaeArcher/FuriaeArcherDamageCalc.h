#pragma once
#include "../../../../Calc.h"
#include "../../../../../../common/parameters/enemyParameters/Normal/furiaeArcher/FuriaeArcherTables.h"
//@class : FuriaeArcherDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : EnemyDamage
// @func : WeepingArrow

class FuriaeArcherDamageCalc : public Calc {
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
