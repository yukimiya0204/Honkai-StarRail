#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/elation/mushyShroomysAdventuresTables/MushyShroomysAdventuresTables.h"
class MushyShroomysAdventures : public LightCone {
public:
    MushyShroomysAdventures(int rank);
private:
    MushyShroomysAdventuresTables mTable;
};