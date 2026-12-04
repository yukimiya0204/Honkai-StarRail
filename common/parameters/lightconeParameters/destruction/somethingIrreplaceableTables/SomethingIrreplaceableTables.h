#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : SomethingIrreplaceableTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAttackBoostTables
// @func : Get
// @func : getHpBoostTables
// @func : getDmgBoostTables
// @func : getAttackBoostValue
// @func : getDmgBoostValue
// @func : getHpHealValue
// @func : getNew_CurrentHpValue
// @func : getAttackBoost
// @func : getDmgBoost
// @func : getHpHeal
// @func : getNew_CurrentHp

class SomethingIrreplaceableTables : public lightconeTable {
public:
    SomethingIrreplaceableTables();
    ~SomethingIrreplaceableTables();

    void Inititalize(int* level) override;
    float getAttackBoostTables() const { return somethingIrreplaceable_AttackBoostTable.Get(); }
    float getHpBoostTables() const { return somethingIrreplaceable_HpBoostTable.Get(); }
    float getDmgBoostTables() const { return somethingIrreplaceable_DmgBoostTable.Get(); }
    float getAttackBoostValue() const { return getAttackBoostTables(); }
    float getDmgBoostValue() const { return getDmgBoostTables(); }
    float getHpHealValue() const { return getHpBoostTables(); }
    int getNew_CurrentHpValue() const { return new_CurrentHp; }

    float getAttackBoost() const { return getAttackBoostTables(); }
    float getDmgBoost() const { return getDmgBoostTables(); }
    float getHpHeal() const { return getHpBoostTables(); }
    int& getNew_CurrentHp() { return new_CurrentHp; }

private:
    const LightconeTable somethingIrreplaceable_AttackBoostTable;
    const LightconeTable somethingIrreplaceable_HpBoostTable;
    const LightconeTable somethingIrreplaceable_DmgBoostTable;
    int new_CurrentHp = 0;
};
