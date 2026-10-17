#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/elation/mushyShroomysAdventuresTables/MushyShroomysAdventuresTables.h"
class MushyShroomysAdventures : public lightcone {
public:
    MushyShroomysAdventures(int rank);
private:
    MushyShroomysAdventuresTables mTable;
};