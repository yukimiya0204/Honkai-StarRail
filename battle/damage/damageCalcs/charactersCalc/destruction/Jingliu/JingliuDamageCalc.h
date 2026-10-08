#include "../../../../DamageCalc.h"

class JingliuDamageCalc : public DamageCalc {
public:
	JingliuDamageCalc();
	virtual ~JingliuDamageCalc();
	float Damage(const Status& attacker, const Status& target, AttackType type, CharacterID characterId, CharacterID enemyId, std::vector<BuffEntry>& buffs, int HitCount, bool isCrit, BattleContext& ctx) override;
};
