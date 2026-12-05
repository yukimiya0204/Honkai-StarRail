#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : CornucopiaTables 
//
//@class : detail
// @@
//


class CornucopiaTables : public lightconeTable {
public:
    CornucopiaTables();
    ~CornucopiaTables();

    void Inititalize(int* level) override;
    float getHealingBoostTables() const { return cornucopia_HealingBoostTable.Get(); }
    float getHealingBoostValue() const { return healingBoost; }

    float getHealingBoost() const { return healingBoost; }

private:
    LightconeTable cornucopia_HealingBoostTable;
    const float healingBoost = 0;
};
