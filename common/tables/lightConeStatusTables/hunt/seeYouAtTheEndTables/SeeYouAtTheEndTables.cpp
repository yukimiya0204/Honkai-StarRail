#include "SeeYouAtTheEndTables.h"

SeeYouAtTheEndTables::SeeYouAtTheEndTables() = default;
SeeYouAtTheEndTables::~SeeYouAtTheEndTables() = default;

void SeeYouAtTheEndTables::Inititalize(int* level)
{
    SeeYouAtTheEnd_CritDmgBoostTable.Initialize({0.24f, 0.28f, 0.32f, 0.36f, 0.40f}, *level);
    SeeYouAtTheEnd_DmgBoostTable.Initialize({0.24f, 0.28f, 0.32f, 0.36f, 0.40f}, *level);
}
