#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class CornucopiaTables : public lightconeTable {
public:
    CornucopiaTables();
    ~CornucopiaTables();

    void Inititalize(int* level) override;
    float getHealingBoostTables() const { return Cornucopia_HealingBoostTable.Get(); }
    float getHealingBoostValue() const { return healingBoost; }

    float getHealingBoost() const { return healingBoost; }

private:
    LightconeTable Cornucopia_HealingBoostTable;
    const float healingBoost = 0;
};
