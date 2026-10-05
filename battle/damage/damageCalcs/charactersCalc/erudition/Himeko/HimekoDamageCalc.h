#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/trajectoryTables/erudition/HimekoTables/HimekoTables.h"

class HimekoDamageCalc : public DamageCalc {
public:
	HimekoDamageCalc();
	virtual ~HimekoDamageCalc();

	HimekoTables mTable;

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
	float SkillDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, int HitCount, bool isCrit);
	float UltDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit);
	float AdditionalDamageCalc(const Status& attacker, const Status& target, std::vector<BuffEntry>& buffs, bool isCrit);
	float CalculateDamage(const Status& attacker, const Status& target, AttackType type, int referStatus, float trajectory, std::vector<BuffEntry>& buffs, bool isCrit);
};
