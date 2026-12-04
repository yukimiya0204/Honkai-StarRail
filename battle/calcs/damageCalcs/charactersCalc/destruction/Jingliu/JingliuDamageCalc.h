#pragma once

#include "../../../../Calc.h"
//@class : JingliuDamageCalc : 景流ダメージ計算
//
//@class : detail : 未実装
// @@


class JingliuDamageCalc : public Calc {
public:
	JingliuDamageCalc();
	virtual ~JingliuDamageCalc();
	float Damage(Character* c, Enemy* e, AttackType type, int HitCount, bool isCrit, float parameter1, float parameter2) override;
};
