#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class DayOneOfMyNewLifeTables : public lightconeTable {
public:
    DayOneOfMyNewLifeTables();
    ~DayOneOfMyNewLifeTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return DayOneOfMyNewLife_DefBoostTable.Get(); }
    float getElementResTables() const { return DayOneOfMyNewLife_ElementResTable.Get(); }

private:
    LightconeTable DayOneOfMyNewLife_DefBoostTable;
    LightconeTable DayOneOfMyNewLife_ElementResTable;
};
