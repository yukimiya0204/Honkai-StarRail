#include "../../../../DamageCalc.h"
#include "../../../../../../common/parameters/characterParameters/abundance/BailuTables/BailuTables.h"

class BailuDamageCalc : public DamageCalc {
public:
    BailuDamageCalc();
    virtual ~BailuDamageCalc();

    void SetTable(void* table) override;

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