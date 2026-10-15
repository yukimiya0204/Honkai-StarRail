#pragma once

#include "../../../LightConeTable.h"

class DartingArrowTables : public LightConeTable {
public:
    DartingArrowTables();
    ~DartingArrowTables();

    void Inititalize(int* level) override;
    float getAttackBoostTables() const { return DartingArrow_AttackBoostTable.Get(); }

private:
    TrajectoryTable DartingArrow_AttackBoostTable;
};
