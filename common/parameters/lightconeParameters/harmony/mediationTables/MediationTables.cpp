#include "MediationTables.h"

MediationTables::MediationTables() = default;
MediationTables::~MediationTables() = default;

void MediationTables::Inititalize(int* level)
{
    mediation_SpdBoostTable.Initialize({12.0f, 14.0f, 16.0f, 18.0f, 20.0f}, *level);
}
