#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class DartingArrowTables : public lightconeTable {
public:
    DartingArrowTables();
    ~DartingArrowTables();

    void Inititalize(int* level) override;
    float getAttackBoostTables() const { return DartingArrow_AttackBoostTable.Get(); }

private:
    LightconeTable DartingArrow_AttackBoostTable;
};
