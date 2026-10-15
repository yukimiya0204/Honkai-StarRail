#include "TodaysGoodLuck.h"

TodaysGoodLuck::TodaysGoodLuck(int rank)
{
    id = 254;
    name = "Today's Good Luck";
    classkey = "TodaysGoodLuck";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
}