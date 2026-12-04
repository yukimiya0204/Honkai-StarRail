#pragma once

#include "../../../../Calc.h"
//@class : LuochaDamageCalc :
//
//@class : detail : まだ未実装
// @@


class LuochaDamageCalc : public Calc {
public:
	LuochaDamageCalc();
	virtual ~LuochaDamageCalc();
	float Damage(Character* c, Enemy* e, AttackType type, int HitCount, bool isCrit, float parameter1, float parameter2) override;
};
