#include "FlyIntoAPinkTomorrow.h"

FlyIntoAPinkTomorrow::FlyIntoAPinkTomorrow(int rank)
{
    id = LIGHTCONE_ID_Fly_Into_A_Pink_Tomorrow;
    name = "Fly Into a Pink Tomorrow";
    classkey = "FlyIntoAPinkTomorrow";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_REMEMBRANCE;
}