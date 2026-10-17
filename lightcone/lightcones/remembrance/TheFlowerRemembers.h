#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/theFlowerRemembersTables/TheFlowerRemembersTables.h"
class TheFlowerRemembers : public lightcone {
public:
    TheFlowerRemembers(int rank);
private:
    TheFlowerRemembersTables mTable;
};