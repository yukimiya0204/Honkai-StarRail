#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/remembrance/theFlowerRemembersTables/TheFlowerRemembersTables.h"
class TheFlowerRemembers : public LightCone {
public:
    TheFlowerRemembers(int rank);
private:
    TheFlowerRemembersTables mTable;
};