#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/trajectoryTables/harmony/BronyaTables/BronyaTables.h"

class BronyaDamageCalc : public DamageCalc {
public:
	BronyaDamageCalc();
	virtual ~BronyaDamageCalc();
	BronyaTables mTable;
	float Damage(const Status& attacker, const Status& target, 
		AttackType type, CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
		std::vector<BuffEntry>& buffs, int HitCount, 
		bool isCrit, BattleContext& ctx) override;
private:
	float Basic_DamageCalc(const Status& attacker, const Status& target,
		CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
		std::vector<BuffEntry>& buffs, int HitCount,
		bool isCrit, BattleContext& ctx) override;
	float Additional_DamageCalc(const Status& attacker, const Status& target,
		CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
		std::vector<BuffEntry>& buffs, int HitCount,
		bool isCrit, BattleContext& ctx) override;
};
