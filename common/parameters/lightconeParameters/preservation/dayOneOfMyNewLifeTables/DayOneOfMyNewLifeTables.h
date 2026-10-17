#pragma once

#include "../../../LightconeTable.h"

class DayOneOfMyNewLifeTables : public lightconeTable {
public:
    DayOneOfMyNewLifeTables();
    ~DayOneOfMyNewLifeTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return DayOneOfMyNewLife_DefBoostTable.Get(); }
    float getElementResTables() const { return DayOneOfMyNewLife_ElementResTable.Get(); }

private:
    TrajectoryTable DayOneOfMyNewLife_DefBoostTable;
    TrajectoryTable DayOneOfMyNewLife_ElementResTable;
};
