#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class SomethingIrreplaceableTables : public lightconeTable {
public:
    SomethingIrreplaceableTables();
    ~SomethingIrreplaceableTables();

    void Inititalize(int* level) override;
    float getAttackBoostTables() const { return SomethingIrreplaceable_AttackBoostTable.Get(); }
    float getHpBoostTables() const { return SomethingIrreplaceable_HpBoostTable.Get(); }
    float getDmgBoostTables() const { return SomethingIrreplaceable_DmgBoostTable.Get(); }
    float getAttackBoostValue() const { return getAttackBoostTables(); }
    float getDmgBoostValue() const { return getDmgBoostTables(); }
    float getHpHealValue() const { return getHpBoostTables(); }
    int getNew_CurrentHpValue() const { return new_CurrentHp; }

    float getAttackBoost() const { return getAttackBoostTables(); }
    float getDmgBoost() const { return getDmgBoostTables(); }
    float getHpHeal() const { return getHpBoostTables(); }
    int& getNew_CurrentHp() { return new_CurrentHp; }

private:
    const LightconeTable SomethingIrreplaceable_AttackBoostTable;
    const LightconeTable SomethingIrreplaceable_HpBoostTable;
    const LightconeTable SomethingIrreplaceable_DmgBoostTable;
    int new_CurrentHp = 0;
};
