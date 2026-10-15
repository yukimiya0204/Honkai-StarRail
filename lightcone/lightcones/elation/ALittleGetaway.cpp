#include "ALittleGetaway.h"

ALittleGetaway::ALittleGetaway(int rank)
{
    id = 252;
    name = "A Little Getaway";
    classkey = "ALittleGetaway";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
}