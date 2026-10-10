#include "../../../../DamageCalc.h"

class JingliuDamageCalc : public DamageCalc {
public:
	JingliuDamageCalc();
	virtual ~JingliuDamageCalc();
	float Damage(Character* c, Enemy* e, AttackType type, int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
};
