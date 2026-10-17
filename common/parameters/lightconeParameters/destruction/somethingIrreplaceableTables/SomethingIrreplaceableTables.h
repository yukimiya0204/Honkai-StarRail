#pragma once

#include "../../../LightconeTable.h"

class SomethingIrreplaceableTables : public lightconeTable {
public:
    SomethingIrreplaceableTables();
    ~SomethingIrreplaceableTables();

    void Inititalize(int* level) override;
    float getAttackBoostTables() const { return SomethingIrreplaceable_AttackBoostTable.Get(); }
    float getHpBoostTables() const { return SomethingIrreplaceable_HpBoostTable.Get(); }
    float getDmgBoostTables() const { return SomethingIrreplaceable_DmgBoostTable.Get(); }
    float getAttackBoostValue() const { return AttackBoost; }
    float getDmgBoostValue() const { return DmgBoost; }
    float getHpHealValue() const { return HpHeal; }
    int getNew_CurrentHpValue() const { return New_CurrentHp; }

    float& getAttackBoost() { return AttackBoost; }
    float& getDmgBoost() { return DmgBoost; }
    float& getHpHeal() { return HpHeal; }
    int& getNew_CurrentHp() { return New_CurrentHp; }

private:
    TrajectoryTable SomethingIrreplaceable_AttackBoostTable;
    TrajectoryTable SomethingIrreplaceable_HpBoostTable;
    TrajectoryTable SomethingIrreplaceable_DmgBoostTable;
    float AttackBoost = 0;
    float DmgBoost = 0;
    float HpHeal = 0;
    int New_CurrentHp = 0;
};
