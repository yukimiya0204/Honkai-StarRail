#include "Reminiscence.h"

Reminiscence::Reminiscence(int rank)
{
    id = LIGHTCONE_ID_Reminiscence;
    name = "Reminiscence";
    classkey = "Reminiscence";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_REMEMBRANCE;
}
