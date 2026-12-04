#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : QuidProQuoTables :
//
//@class : detail
// @@
//
//@class public
// @func : getEPTables
// @func : Get

class QuidProQuoTables : public lightconeTable {
public:
    QuidProQuoTables();
    ~QuidProQuoTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return quidProQuo_EPTable.Get(); }

private:
    LightconeTable quidProQuo_EPTable;
};
