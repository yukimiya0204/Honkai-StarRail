#pragma once

#include "../../../LightconeTable.h"

class PostOpConversationTables : public lightconeTable {
public:
    PostOpConversationTables();
    ~PostOpConversationTables();

    void Inititalize(int* level) override;
    float getEnergyRegenRateTables() const { return PostOpConversation_EnergyRegenRateTable.Get(); }
    float getHealingBoostTables() const { return PostOpConversation_HealingBoostTable.Get(); }

private:
    TrajectoryTable PostOpConversation_EnergyRegenRateTable;
    TrajectoryTable PostOpConversation_HealingBoostTable;
};
