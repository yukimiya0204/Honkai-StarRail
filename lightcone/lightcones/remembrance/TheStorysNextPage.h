#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/theStorysNextPageTables/TheStorysNextPageTables.h"
//@class : TheStorysNextPage :
//
//@class : detail
// @@
//
//@class public

class TheStorysNextPage : public Lightcone {
public:
    TheStorysNextPage(int rank);
private:
    TheStorysNextPageTables mTable;
};