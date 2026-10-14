#pragma once

#include "../../../LightConeTable.h"
class QuidProQuoTables : public LightConeTable {
public:
    QuidProQuoTables();
    ~QuidProQuoTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable QuidProQuo_EPTable;
};
