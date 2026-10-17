#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/trajectoryTables/abundance/BailuTables/BailuTables.h"

class BailuDamageCalc : public DamageCalc {
public:
    BailuDamageCalc();
    virtual ~BailuDamageCalc();

    void SetTable(void* table)
    {
        mTable = dynamic_cast<BailuTables*>table;
    }

    float Damage(
        Character* c,
        Enemy* e,
        AttackType type,
        int HitCount,
        bool isCrit, float parameter1, float parameter2,
        BattleContext& ctx) override;
private:
    BailuTables* mTable;

    float Basic_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
};