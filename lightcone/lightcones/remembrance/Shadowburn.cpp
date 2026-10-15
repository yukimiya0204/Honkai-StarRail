#include "Shadowburn.h"

Shadowburn::Shadowburn(int rank)
{
    id = LIGHTCONE_ID_Shadowburn;
    name = "Shadowburn";
    classkey = "Shadowburn";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_REMEMBRANCE;
}
