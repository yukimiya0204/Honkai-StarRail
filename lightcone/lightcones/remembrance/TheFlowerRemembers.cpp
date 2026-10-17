#include "TheFlowerRemembers.h"

TheFlowerRemembers::TheFlowerRemembers(int rank)
{
    id = lightcone_ID_The_Flower_Remembers;
    name = "The Flower Remembers";
    classkey = "TheFlowerRemembers";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_REMEMBRANCE;
}