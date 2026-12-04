#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : MultiplicationTables :
//
//@class : detail
// @@
//
//@class public
// @func : getActionPointsTables
// @func : Get

class MultiplicationTables : public lightconeTable {
public:
    MultiplicationTables();
    ~MultiplicationTables();

    void Inititalize(int* level) override;
    float getActionPointsTables() const { return multiplication_ActionPointsTable.Get(); }

private:
    LightconeTable multiplication_ActionPointsTable;
};
