#include "WhatIsRealTables.h"

WhatIsRealTables::WhatIsRealTables() = default;
WhatIsRealTables::~WhatIsRealTables() = default;

void WhatIsRealTables::Inititalize(int* level)
{
    whatIsReal_BreakEffectTable.Initialize({0.24f, 0.30f, 0.36f, 0.42f, 0.48f}, *level);
    whatIsReal_HealRateTable.Initialize({0.02f, 0.025f, 0.03f, 0.035f, 0.04f}, *level);
}
