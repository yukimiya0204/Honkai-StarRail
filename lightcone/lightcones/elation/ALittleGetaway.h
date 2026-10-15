#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/elation/aLittleGetawayTables/ALittleGetawayTables.h"
class ALittleGetaway : public LightCone {
public:
    ALittleGetaway(int rank);
private:
    ALittleGetawayTables mTable;
};