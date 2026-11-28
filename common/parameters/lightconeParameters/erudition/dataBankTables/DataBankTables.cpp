#include "DataBankTables.h"

DataBankTables::DataBankTables() = default;
DataBankTables::~DataBankTables() = default;

void DataBankTables::Inititalize(int* level)
{
    dataBank_UltDmgBoostTable.Initialize({0.28f, 0.35f, 0.42f, 0.49f, 0.56f}, *level);
}
