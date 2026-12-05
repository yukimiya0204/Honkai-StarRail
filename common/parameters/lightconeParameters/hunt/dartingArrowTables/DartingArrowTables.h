#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : DartingArrowTables :
//
//@class : detail
// @@



class DartingArrowTables : public lightconeTable {
public:
    DartingArrowTables();
    ~DartingArrowTables();

    void Inititalize(int* level) override;
    float getAttackBoostTables() const { return dartingArrow_AttackBoostTable.Get(); }

private:
    LightconeTable dartingArrow_AttackBoostTable;
};
