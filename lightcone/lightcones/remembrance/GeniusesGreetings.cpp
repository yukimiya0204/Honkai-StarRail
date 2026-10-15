#include "GeniusesGreetings.h"

GeniusesGreetings::GeniusesGreetings(int rank)
{
    id = LIGHTCONE_ID_Geniuses_Greetings;
    name = "Geniuses' Greetings";
    classkey = "GeniusesGreetings";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_REMEMBRANCE;
}