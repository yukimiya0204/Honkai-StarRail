#include "../../../../DamageCalc.h"

class LuochaDamageCalc : public DamageCalc {
public:
	LuochaDamageCalc();
	virtual ~LuochaDamageCalc();
	float Damage(const Character& c, const Enemy& e, AttackType type, int HitCount, bool isCrit, BattleContext& ctx) override;
};
