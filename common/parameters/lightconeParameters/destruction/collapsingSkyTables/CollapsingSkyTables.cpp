#include "CollapsingSkyTables.h"

CollapsingSkyTables::CollapsingSkyTables() = default;
CollapsingSkyTables::~CollapsingSkyTables() = default;

void CollapsingSkyTables::Inititalize(int* level)
{
    collapsingSky_DmgBoostTable.Initialize({0.20f, 0.25f, 0.30f, 0.35f, 0.40f}, *level);
}
