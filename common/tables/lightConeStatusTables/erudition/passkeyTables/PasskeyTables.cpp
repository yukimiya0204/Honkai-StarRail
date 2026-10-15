#include "PasskeyTables.h"

PasskeyTables::PasskeyTables() = default;
PasskeyTables::~PasskeyTables() = default;

void PasskeyTables::Inititalize(int* level)
{
    Passkey_EPTable.Initialize({8.0f, 9.0f, 10.0f, 11.0f, 12.0f}, *level);
}
