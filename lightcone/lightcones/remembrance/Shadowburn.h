#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/remembrance/shadowburnTables/ShadowburnTables.h"
class Shadowburn : public LightCone {
public:
    Shadowburn(int rank);
private:
    ShadowburnTables mTable;
};
