#include "../../../../DamageCalc.h"

class LuochaDamageCalc : public DamageCalc {
public:
	LuochaDamageCalc();
	virtual ~LuochaDamageCalc();
	float Damage(Character* c, Enemy* e, AttackType type, int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
};
