#include "ASecretVowTables.h"

ASecretVowTables::ASecretVowTables() = default;
ASecretVowTables::~ASecretVowTables() = default;

void ASecretVowTables::Inititalize(int* level)
{
    ASecretVow_DmgBoostTable.Initialize({0.20f, 0.25f, 0.30f, 0.35f, 0.40f}, *level);
}
