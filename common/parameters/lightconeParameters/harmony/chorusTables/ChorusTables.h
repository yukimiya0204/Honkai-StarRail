#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class ChorusTables : public lightconeTable {
public:
    ChorusTables();
    ~ChorusTables();

    void Inititalize(int* level) override;
    float getAttackBoostTables() const { return Chorus_AttackBoostTable.Get(); }

private:
    LightconeTable Chorus_AttackBoostTable;
};
