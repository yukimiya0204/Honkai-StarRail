#include "MeshingCogsTables.h"

MeshingCogsTables::MeshingCogsTables() = default;
MeshingCogsTables::~MeshingCogsTables() = default;

void MeshingCogsTables::Inititalize(int* level)
{
    MeshingCogs_EPTable.Initialize({4.0f, 5.0f, 6.0f, 7.0f, 8.0f}, *level);
}
