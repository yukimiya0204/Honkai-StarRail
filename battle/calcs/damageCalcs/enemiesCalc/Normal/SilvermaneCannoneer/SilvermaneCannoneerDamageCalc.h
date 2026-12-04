#pragma once
#include "../../../../Calc.h"
#include "../../../../../../common/parameters/enemyParameters/Normal/silvermaneCannoneer/SilvermaneCannoneerTables.h"
//@class : SilvermaneCannoneerDamageCalc :
//
//@class : detail
// @@
//
//@class public
// @func : EnemyDamage
// @func : Barrage
// @func : Barrage_Adjacent
// @func : followUp

class SilvermaneCannoneerDamageCalc : public Calc {
public:
	SilvermaneCannoneerDamageCalc();
	~SilvermaneCannoneerDamageCalc();

	SilvermaneCannoneerTables mTable;

	float EnemyDamage(Character* c, Enemy* e, ActType type, int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
	float Barrage(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx);
	float Barrage_Adjacent(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx);
	float followUp(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx);
};
