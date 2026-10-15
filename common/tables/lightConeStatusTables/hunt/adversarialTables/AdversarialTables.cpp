#include "AdversarialTables.h"

AdversarialTables::AdversarialTables() = default;
AdversarialTables::~AdversarialTables() = default;

void AdversarialTables::Inititalize(int* level)
{
    Adversarial_SpeedBoostTable.Initialize({0.10f, 0.12f, 0.14f, 0.16f, 0.18f}, *level);
}
