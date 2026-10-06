#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/trajectoryTables/abundance/BailuTables/BailuTables.h"

class BailuDamageCalc : public DamageCalc {
public:
    BailuDamageCalc();
    virtual ~BailuDamageCalc();

    BailuTables mTable;

    float Damage(
        const Status& attacker, 
        const Status& target, 
        AttackType type,
        CharacterID characterId,
        EnemyID enemyId,
        Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs,
        int HitCount,
        bool isCrit,
        BattleContext& ctx) override;
private:

    float Basic_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) override;
};