#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/theStorysNextPageTables/TheStorysNextPageTables.h"
class TheStorysNextPage : public Lightcone {
public:
    TheStorysNextPage(int rank);
private:
    TheStorysNextPageTables mTable;
};