#include "MediationTables.h"

MediationTables::MediationTables() = default;
MediationTables::~MediationTables() = default;

void MediationTables::Inititalize(int* level)
{
    Mediation_SpdBoostTable.Initialize({0.12, 0.14, 0.16, 0.18, 0.20}, *level);
}
