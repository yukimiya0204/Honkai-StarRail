#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/shadowburnTables/ShadowburnTables.h"
class Shadowburn : public lightcone {
public:
    Shadowburn(int rank);
private:
    ShadowburnTables mTable;
};
