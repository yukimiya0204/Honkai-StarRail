#include "FlamesAfarTables.h"

FlamesAfarTables::FlamesAfarTables() = default;
FlamesAfarTables::~FlamesAfarTables() = default;

void FlamesAfarTables::Inititalize(int* level)
{
    FlamesAfar_DmgBoostTable.Initialize({0.25f, 0.31f, 0.37f, 0.43f, 0.50f}, *level);
}
