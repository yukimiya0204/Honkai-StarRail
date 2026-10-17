#include "Reminiscence.h"

Reminiscence::Reminiscence(int rank)
{
    id = lightcone_ID_Reminiscence;
    name = "Reminiscence";
    classkey = "Reminiscence";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_REMEMBRANCE;
}
