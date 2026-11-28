#include "LingeringTearTables.h"

LingeringTearTables::LingeringTearTables() = default;
LingeringTearTables::~LingeringTearTables() = default;

void LingeringTearTables::Inititalize(int* level)
{
	lingeringTear_CritDmgTable.Initialize({0.20f, 0.25f, 0.30f, 0.35f, 0.40f}, *level);
}
