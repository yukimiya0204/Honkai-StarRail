#include "FermataTables.h"

FermataTables::FermataTables() = default;
FermataTables::~FermataTables() = default;

void FermataTables::Inititalize(int* level)
{
    Fermata_BreakEffectBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    Fermata_DmgBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
}
