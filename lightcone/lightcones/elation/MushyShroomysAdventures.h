#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/elation/mushyShroomysAdventuresTables/MushyShroomysAdventuresTables.h"
//@class : MushyShroomysAdventures :
//
//@class : detail
// @@
//
//@class public
// @func : res

class MushyShroomysAdventures : public Lightcone {
public:
    MushyShroomysAdventures(int rank);
private:
    MushyShroomysAdventuresTables mTable;
};