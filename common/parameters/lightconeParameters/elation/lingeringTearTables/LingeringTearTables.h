#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : LingeringTearTables :
//
//@class : detail
// @@

class LingeringTearTables : public lightconeTable {
public:
    LingeringTearTables();
    ~LingeringTearTables();

    void Inititalize(int* level) override;
    float getCritDmgTables() const { return lingeringTear_CritDmgTable.Get(); }

private:
    LightconeTable lingeringTear_CritDmgTable;
};
