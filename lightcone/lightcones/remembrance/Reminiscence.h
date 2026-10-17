#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/reminiscenceTables/ReminiscenceTables.h"
class Reminiscence : public Lightcone {
public:
    Reminiscence(int rank);
private:
    ReminiscenceTables mTable;
};
