#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/trajectoryTables/destruction/ClaraTables/ClaraTables.h"

class ClaraDamageCalc : public DamageCalc {
public:
	ClaraDamageCalc();
	virtual ~ClaraDamageCalc();
	ClaraTables mTable;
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
	float FollowUp_DamageCalc(const Status& attacker, const Status& target,
		CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
		std::vector<BuffEntry>& buffs, int HitCount,
		bool isCrit, BattleContext& ctx) override;
	float EnhancedFollowUp_DamageCalc(const Status& attacker, const Status& target,
		CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
		std::vector<BuffEntry>& buffs, int HitCount,
		bool isCrit, BattleContext& ctx) override;
	float EnhancedFollowUpAdjacent_DamageCalc(const Status& attacker, const Status& target,
		CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
		std::vector<BuffEntry>& buffs, int HitCount,
		bool isCrit, BattleContext& ctx) override;

	float counterAdjacent = 0.0f;
};