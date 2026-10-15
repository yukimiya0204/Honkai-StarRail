#include "DreamvilleAdventureTables.h"

DreamvilleAdventureTables::DreamvilleAdventureTables() = default;
DreamvilleAdventureTables::~DreamvilleAdventureTables() = default;

void DreamvilleAdventureTables::Inititalize(int* level)
{
    DreamvilleAdventure_DmgBoostTable.Initialize({0.12f, 0.14f, 0.16f, 0.18f, 0.20f}, *level);
}
