#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ALittleGetawayTables :
//
//@class : detail
// @@
//
//@class public

class ALittleGetawayTables : public lightconeTable {
public:
    ALittleGetawayTables();
    ~ALittleGetawayTables();

    void Inititalize(int* level) override;

private:
};
