#include "SneeringTables.h"

SneeringTables::SneeringTables() = default;
SneeringTables::~SneeringTables() = default;

void SneeringTables::Inititalize(int* level)
{
	Sneering_CritDmgTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
}
