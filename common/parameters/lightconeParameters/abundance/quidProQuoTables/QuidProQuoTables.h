#pragma once

#include "../../../LightconeTable.h"

class QuidProQuoTables : public lightconeTable {
public:
    QuidProQuoTables();
    ~QuidProQuoTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return QuidProQuo_EPTable.Get(); }

private:
    TrajectoryTable QuidProQuo_EPTable;
};
