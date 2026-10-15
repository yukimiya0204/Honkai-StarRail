#include "PlanetaryRendezvousTables.h"

PlanetaryRendezvousTables::PlanetaryRendezvousTables() = default;
PlanetaryRendezvousTables::~PlanetaryRendezvousTables() = default;

void PlanetaryRendezvousTables::Inititalize(int* level)
{
    PlanetaryRendezvous_DmgBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
}
