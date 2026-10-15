#pragma once

#include "../../../LightConeTable.h"

class QuidProQuoTables : public LightConeTable {
public:
    QuidProQuoTables();
    ~QuidProQuoTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return QuidProQuo_EPTable.Get(); }

private:
    TrajectoryTable QuidProQuo_EPTable;
};
