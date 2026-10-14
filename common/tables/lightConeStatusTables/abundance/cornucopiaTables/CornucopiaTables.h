#pragma once

#include "../../../LightConeTable.h"
class CornucopiaTables : public LightConeTable {
public:
    CornucopiaTables();
    ~CornucopiaTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable Cornucopia_HealingBoostTable;
};

