#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/remembrance/sweatNowCryLessTables/SweatNowCryLessTables.h"
class SweatNowCryLess : public LightCone {
public:
    SweatNowCryLess(int rank);
private:
    SweatNowCryLessTables mTable;
};