#pragma once
#include "../../../../Calc.h"
#include "../../../../../../common/parameters/enemyParameters/Normal/silvermaneSoldier/SilvermaneSoldierTables.h"
//@class : SilvermaneSoldierDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : EnemyDamage
// @func : act

class SilvermaneSoldierDamageCalc : public Calc {
public:
	SilvermaneSoldierDamageCalc();
	~SilvermaneSoldierDamageCalc();

	SilvermaneSoldierTables mTable;

	float EnemyDamage(Character* c, Enemy* e, ActType type, int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
	float act(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx);
};
