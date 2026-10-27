#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class TheMolesWelcomeYouTables : public lightconeTable {
public:
    TheMolesWelcomeYouTables();
    ~TheMolesWelcomeYouTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return TheMolesWelcomeYou_AtkBoostTable.Get(); }

private:
    LightconeTable TheMolesWelcomeYou_AtkBoostTable;
};
