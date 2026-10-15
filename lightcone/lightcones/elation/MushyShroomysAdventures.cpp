#include "MushyShroomysAdventures.h"

MushyShroomysAdventures::MushyShroomysAdventures(int rank)
{
    id = 253;
    name = "Mushy Shroomy's Adventures";
    classkey = "MushyShroomysAdventures";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
}