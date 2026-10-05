#include "../../../../DamageCalc.h"

class LuochaDamageCalc : public DamageCalc {
public:
	LuochaDamageCalc();
	virtual ~LuochaDamageCalc();
	float Damage(const Status& attacker, const Status& target, AttackType type, CharacterID characterId, EnemyID enemyId, std::vector<BuffEntry>& buffs, int HitCount, bool isCrit, BattleContext& ctx) override;
};
