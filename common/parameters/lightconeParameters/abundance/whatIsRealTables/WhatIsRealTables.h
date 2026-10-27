#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class WhatIsRealTables : public lightconeTable {
public:
    WhatIsRealTables();
    ~WhatIsRealTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return WhatIsReal_BreakEffectTable.Get(); }
    float getHealRateTables() const { return WhatIsReal_HealRateTable.Get(); }
    float getHealValue() const { return healValue; }

private:
    LightconeTable WhatIsReal_BreakEffectTable;
    LightconeTable WhatIsReal_HealRateTable;
    float healValue = 800.0f;
};
