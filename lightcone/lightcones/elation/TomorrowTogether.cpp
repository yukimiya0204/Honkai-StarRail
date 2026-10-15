#include "TomorrowTogether.h"

TomorrowTogether::TomorrowTogether(int rank)
{
    id = 255;
    name = "Tomorrow, Together";
    classkey = "TomorrowTogether";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
}