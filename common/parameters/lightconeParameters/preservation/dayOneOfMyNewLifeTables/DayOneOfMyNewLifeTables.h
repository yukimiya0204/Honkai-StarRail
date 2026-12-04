#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : DayOneOfMyNewLifeTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDefBoostTables
// @func : Get
// @func : getElementResTables

class DayOneOfMyNewLifeTables : public lightconeTable {
public:
    DayOneOfMyNewLifeTables();
    ~DayOneOfMyNewLifeTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return dayOneOfMyNewLife_DefBoostTable.Get(); }
    float getElementResTables() const { return dayOneOfMyNewLife_ElementResTable.Get(); }

private:
    LightconeTable dayOneOfMyNewLife_DefBoostTable;
    LightconeTable dayOneOfMyNewLife_ElementResTable;
};
