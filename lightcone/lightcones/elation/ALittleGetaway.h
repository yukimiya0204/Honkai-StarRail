#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/elation/aLittleGetawayTables/ALittleGetawayTables.h"
//@class : ALittleGetaway :
//
//@class : detail
// @@
//
//@class public

class ALittleGetaway : public Lightcone {
public:
    ALittleGetaway(int rank);
private:
    ALittleGetawayTables mTable;
};