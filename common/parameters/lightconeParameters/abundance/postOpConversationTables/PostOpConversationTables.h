#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : PostOpConversationTables :
//
//@class : detail
// @@
//
//@class public
// @func : getEnergyRegenRateTables
// @func : Get
// @func : getHealingBoostTables

class PostOpConversationTables : public lightconeTable {
public:
    PostOpConversationTables();
    ~PostOpConversationTables();

    void Inititalize(int* level) override;
    float getEnergyRegenRateTables() const { return postOpConversation_EnergyRegenRateTable.Get(); }
    float getHealingBoostTables() const { return postOpConversation_HealingBoostTable.Get(); }

private:
    LightconeTable postOpConversation_EnergyRegenRateTable;
    LightconeTable postOpConversation_HealingBoostTable;
};
