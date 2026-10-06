#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/trajectoryTables/hunt/SeeleTables/SeeleTables.h"

class SeeleDamageCalc : public DamageCalc {
public:
	SeeleDamageCalc();
	virtual ~SeeleDamageCalc();
	SeeleTables mTable;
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
	float Ult_DamageCalc(const Status& attacker, const Status& target,
		CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
		std::vector<BuffEntry>& buffs, int HitCount,
		bool isCrit, BattleContext& ctx) override;
	float FollowUp_DamageCalc(const Status& attacker, const Status& target,
		CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
		std::vector<BuffEntry>& buffs, int HitCount,
		bool isCrit, BattleContext& ctx) override;
};
