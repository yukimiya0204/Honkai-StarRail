#pragma once

#include "../../../../Calc.h"
//@class : LuochaDamageCalc :
//
//@class : detail
// @@
//
//@class public

class LuochaDamageCalc : public Calc {
public:
	LuochaDamageCalc();
	virtual ~LuochaDamageCalc();
	float Damage(Character* c, Enemy* e, AttackType type, int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
};
