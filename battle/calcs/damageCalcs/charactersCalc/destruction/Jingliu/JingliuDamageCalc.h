#pragma once

#include "../../../../Calc.h"
//@class : JingliuDamageCalc :
//
//@class : detail
// @@
//
//@class public

class JingliuDamageCalc : public Calc {
public:
	JingliuDamageCalc();
	virtual ~JingliuDamageCalc();
	float Damage(Character* c, Enemy* e, AttackType type, int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
};
