#include "VictoryInABlink.h"

VictoryInABlink::VictoryInABlink(int rank)
{
    id = LIGHTCONE_ID_Victory_In_A_Blink;
    name = "Victory In a Blink";
    classkey = "VictoryInABlink";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_REMEMBRANCE;
}