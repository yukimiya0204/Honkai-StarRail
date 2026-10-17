#include "VictoryInABlink.h"

VictoryInABlink::VictoryInABlink(int rank)
{
    id = lightcone_ID_Victory_In_A_Blink;
    name = "Victory In a Blink";
    classkey = "VictoryInABlink";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_REMEMBRANCE;
}