#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/trajectoryTables/abundance/BailuTables/BailuTables.h"

class BailuDamageCalc : public DamageCalc {
public:
    BailuDamageCalc();
    virtual ~BailuDamageCalc();

    BailuTables mTable;

    float Damage(
        Character* c,
        Enemy* e,
        AttackType type,
        int HitCount,
        bool isCrit,
        BattleContext& ctx) override;
private:

    float Basic_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, BattleContext& ctx) override;
};