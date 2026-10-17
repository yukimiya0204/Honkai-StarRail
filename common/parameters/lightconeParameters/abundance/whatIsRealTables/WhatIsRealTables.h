#pragma once

#include "../../../LightconeTable.h"

class WhatIsRealTables : public lightconeTable {
public:
    WhatIsRealTables();
    ~WhatIsRealTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return WhatIsReal_BreakEffectTable.Get(); }
    float getHealRateTables() const { return WhatIsReal_HealRateTable.Get(); }
    float getHealValue() const { return HealValue; }

private:
    TrajectoryTable WhatIsReal_BreakEffectTable;
    TrajectoryTable WhatIsReal_HealRateTable;
    float HealValue = 800.0f;
};
