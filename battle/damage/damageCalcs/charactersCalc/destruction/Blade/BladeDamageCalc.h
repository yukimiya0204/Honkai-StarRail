#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/trajectoryTables/destruction/BladeTables/BladeTables.h"

class BladeDamageCalc : public DamageCalc {
public:
	BladeDamageCalc();
	virtual ~BladeDamageCalc();
	BladeTables mTable;
    float Damage(Character* c, Enemy* e, AttackType type,
        int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

private:
    float Basic_DamageCalc(Character* c, Enemy* e, int HitCount,
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

    float EnhancedBasic_DamageCalc(Character* c, Enemy* e, int HitCount,
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

    float EnhancedBasicAdjacent_DamageCalc(Character* c, Enemy* e, int HitCount,
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

    float Ult_DamageCalc(Character* c, Enemy* e, int HitCount,
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

    float UltAdjacent_DamageCalc(Character* c, Enemy* e, int HitCount,
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
    
    float FollowUp_DamageCalc(Character* c, Enemy* e, int HitCount,
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

    float Basic_HitCount(int hitCount);
};
