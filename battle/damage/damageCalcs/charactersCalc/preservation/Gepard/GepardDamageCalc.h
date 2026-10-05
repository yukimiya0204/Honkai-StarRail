#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/trajectoryTables/preservation/GepardTables/GepardTables.h"

class GepardDamageCalc : public DamageCalc {
public:
	GepardDamageCalc();
	virtual ~GepardDamageCalc();

	GepardTables mTable;

	float Damage(
		const Status& attacker,
		const Status& target,
		AttackType type,
		CharacterID characterId,
		EnemyID enemyId,
		std::vector<BuffEntry>& buffs,
		int HitCount,
		bool isCrit,
		BattleContext& ctx) override;

private:
	float BasicDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit);
	float SkillDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit);
	float CalculateDamage(const Status& attacker, const Status& target, AttackType type, int referStatus, float trajectory, std::vector<BuffEntry>& buffs, bool isCrit);
};
