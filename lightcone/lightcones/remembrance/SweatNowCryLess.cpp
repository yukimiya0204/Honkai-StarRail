#include "SweatNowCryLess.h"

SweatNowCryLess::SweatNowCryLess(int rank)
{
    id = lightcone_ID_Sweat_Now_Cry_Less;
    name = "Sweat Now, Cry Less";
    classkey = "SweatNowCryLess";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_REMEMBRANCE;
}