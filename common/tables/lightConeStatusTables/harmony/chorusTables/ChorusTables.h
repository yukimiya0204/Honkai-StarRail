#pragma once

#include "../../../LightConeTable.h"

class ChorusTables : public LightConeTable {
public:
    ChorusTables();
    ~ChorusTables();

    void Inititalize(int* level) override;
    float getAttackBoostTables() const { return Chorus_AttackBoostTable.Get(); }

private:
    TrajectoryTable Chorus_AttackBoostTable;
};
