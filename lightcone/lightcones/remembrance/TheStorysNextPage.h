#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/theStorysNextPageTables/TheStorysNextPageTables.h"
class TheStorysNextPage : public lightcone {
public:
    TheStorysNextPage(int rank);
private:
    TheStorysNextPageTables mTable;
};