#pragma once

#include "../../../LightConeTable.h"

class TheMolesWelcomeYouTables : public LightConeTable {
public:
    TheMolesWelcomeYouTables();
    ~TheMolesWelcomeYouTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return TheMolesWelcomeYou_AtkBoostTable.Get(); }

private:
    TrajectoryTable TheMolesWelcomeYou_AtkBoostTable;
};
