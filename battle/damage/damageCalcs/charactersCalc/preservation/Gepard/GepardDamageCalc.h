#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/trajectoryTables/preservation/GepardTables/GepardTables.h"

class GepardDamageCalc : public DamageCalc {
public:
	GepardDamageCalc();
	virtual ~GepardDamageCalc();

	GepardTables mTable;

	float Damage(const Status& attacker, const Status& target, 
		AttackType type, CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
		std::vector<BuffEntry>& buffs, int HitCount, 
		bool isCrit, BattleContext& ctx) override;

private:
	float Basic_DamageCalc(const Status& attacker, const Status& target,
		CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
		std::vector<BuffEntry>& buffs, int HitCount,
		bool isCrit, BattleContext& ctx) override;
	float Skill_DamageCalc(const Status& attacker, const Status& target,
		CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
		std::vector<BuffEntry>& buffs, int HitCount,
		bool isCrit, BattleContext& ctx) override;
};
