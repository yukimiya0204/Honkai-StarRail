#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/elation/aLittleGetawayTables/ALittleGetawayTables.h"
class ALittleGetaway : public lightcone {
public:
    ALittleGetaway(int rank);
private:
    ALittleGetawayTables mTable;
};