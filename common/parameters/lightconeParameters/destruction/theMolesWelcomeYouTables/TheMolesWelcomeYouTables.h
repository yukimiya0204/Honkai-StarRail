#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : TheMolesWelcomeYouTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtkBoostTables
// @func : Get

class TheMolesWelcomeYouTables : public lightconeTable {
public:
    TheMolesWelcomeYouTables();
    ~TheMolesWelcomeYouTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return theMolesWelcomeYou_AtkBoostTable.Get(); }

private:
    LightconeTable theMolesWelcomeYou_AtkBoostTable;
};
