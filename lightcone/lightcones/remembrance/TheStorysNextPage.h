#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/remembrance/theStorysNextPageTables/TheStorysNextPageTables.h"
class TheStorysNextPage : public LightCone {
public:
    TheStorysNextPage(int rank);
private:
    TheStorysNextPageTables mTable;
};