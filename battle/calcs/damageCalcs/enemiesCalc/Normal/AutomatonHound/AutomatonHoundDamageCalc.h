#pragma once
#include "../../../../Calc.h"
#include "../../../../../../common/parameters/enemyParameters/Normal/automatonHound/AutomatonHoundTables.h"
//@class : AutomatonHoundDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : EnemyDamage
// @func : VerticalStrike

class AutomatonHoundDamageCalc : public Calc {
public:
	AutomatonHoundDamageCalc();
	~AutomatonHoundDamageCalc();

	float EnemyDamage(Character* c, Enemy* e, ActType type, int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
	float VerticalStrike(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx);
    AutomatonHoundTables mTable;
};
